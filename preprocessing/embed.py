
from pathlib import Path
import re
import json

import numpy as np
from sentence_transformers import SentenceTransformer


# --------------------------------------------------
# 1. Configuration
# --------------------------------------------------

BASE_DIR = Path(__file__).resolve().parent

INPUT_FILE = BASE_DIR / "Frankenstein_clean.txt"
OUTPUT_DIR = BASE_DIR / "output"

MODEL_NAME = "sentence-transformers/all-MiniLM-L6-v2"

CHUNK_SIZE = 200
OVERLAP = 30
BATCH_SIZE = 32


# --------------------------------------------------
# 2. Load the embedding model
# --------------------------------------------------

def load_model():

    print("Loading embedding model...")

    model = SentenceTransformer(MODEL_NAME)

    print(f"Model loaded: {MODEL_NAME}")
    print(f"Device: {model.device}")
    print(f"Embedding dimensions: {model.get_embedding_dimension()}")

    return model


# --------------------------------------------------
# 3. Read the cleaned book
# --------------------------------------------------

def read_book():

    if not INPUT_FILE.exists():
        raise FileNotFoundError(f"File not found: {INPUT_FILE}")

    return INPUT_FILE.read_text(encoding="utf-8")


# --------------------------------------------------
# 4. Split text into paragraphs and sections
# --------------------------------------------------

def extract_paragraphs(text):

    paragraphs = re.split(r"\n\s*\n", text)

    sections = []
    current_section = None

    for paragraph in paragraphs:

        paragraph = re.sub(r"\s+", " ", paragraph).strip()

        if not paragraph:
            continue

        match = re.fullmatch(r"(Letter|Chapter)\s+(\d+)", paragraph)

        if match:
            current_section = f"{match.group(1)} {match.group(2)}"
            continue

        if current_section is None:
            continue

        sections.append({
            "section": current_section,
            "text": paragraph
        })

    return sections


# --------------------------------------------------
# 5. Split paragraphs into token-based chunks
# --------------------------------------------------

def create_chunks(paragraphs, tokenizer):

    chunks = []
    current_text = []
    current_section = None
    current_tokens = 0

    def save_chunk():

        nonlocal current_text, current_tokens

        if not current_text:
            return

        chunks.append({
            "chunk_id": len(chunks),
            "section": current_section,
            "text": "\n\n".join(current_text),
            "token_count": current_tokens
        })

        current_text = []
        current_tokens = 0

    for paragraph in paragraphs:

        section = paragraph["section"]
        text = paragraph["text"]

        tokens = tokenizer.encode(
            text,
            add_special_tokens=False
        )

        # Start a new chunk when the section changes.
        if current_section != section:
            save_chunk()
            current_section = section

        # Split paragraphs larger than CHUNK_SIZE.
        if len(tokens) > CHUNK_SIZE:

            save_chunk()

            start = 0

            while start < len(tokens):

                end = start + CHUNK_SIZE
                token_slice = tokens[start:end]

                chunk_text = tokenizer.decode(
                    token_slice,
                    skip_special_tokens=True
                )

                chunks.append({
                    "chunk_id": len(chunks),
                    "section": section,
                    "text": chunk_text,
                    "token_count": len(token_slice)
                })

                if end >= len(tokens):
                    break

                start = end - OVERLAP

            continue

        # Check whether the paragraph fits in the current chunk.
        separator_tokens = 2 if current_text else 0

        if current_tokens + len(tokens) + separator_tokens > CHUNK_SIZE:
            save_chunk()

        current_text.append(text)
        current_tokens += len(tokens)

        if len(current_text) > 1:
            current_tokens += 2

    save_chunk()

    return chunks


# --------------------------------------------------
# 6. Validate chunks
# --------------------------------------------------

def validate_chunks(chunks):

    if not chunks:
        raise ValueError("No chunks were generated.")

    token_counts = [chunk["token_count"] for chunk in chunks]

    print("\n--- Chunk Validation ---")
    print(f"Minimum tokens: {min(token_counts)}")
    print(f"Maximum tokens: {max(token_counts)}")
    print(f"Average tokens: {sum(token_counts) / len(token_counts):.2f}")

    oversized = [
        chunk for chunk in chunks
        if chunk["token_count"] > CHUNK_SIZE
    ]

    print(f"Chunks exceeding {CHUNK_SIZE} tokens: {len(oversized)}")

    print("\n--- First Three Chunks ---")

    for chunk in chunks[:3]:
        print(f"\nChunk {chunk['chunk_id']} | {chunk['section']}")
        print(f"Tokens: {chunk['token_count']}")
        print(chunk["text"])


# --------------------------------------------------
# 7. Generate embeddings
# --------------------------------------------------

def generate_embeddings(model, chunks):

    texts = [chunk["text"] for chunk in chunks]

    print(f"\nGenerating embeddings for {len(texts)} chunks...")

    embeddings = model.encode(
        texts,
        batch_size=BATCH_SIZE,
        convert_to_numpy=True,
        normalize_embeddings=True,
        show_progress_bar=True
    )

    return np.asarray(embeddings, dtype=np.float32)


# --------------------------------------------------
# 8. Save embeddings and metadata
# --------------------------------------------------

def save_output(embeddings, chunks):

    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)

    np.save(OUTPUT_DIR / "embeddings.npy", embeddings)

    with open(OUTPUT_DIR / "metadata.jsonl", "w", encoding="utf-8") as file:

        for chunk in chunks:
            file.write(json.dumps(chunk, ensure_ascii=False) + "\n")

    manifest = {
        "model": MODEL_NAME,
        "dimensions": int(embeddings.shape[1]),
        "records": int(embeddings.shape[0]),
        "dtype": "float32",
        "normalized": True,
        "chunk_size": CHUNK_SIZE,
        "overlap": OVERLAP
    }

    with open(OUTPUT_DIR / "manifest.json", "w", encoding="utf-8") as file:
        json.dump(manifest, file, indent=4)

    print("\nOutput saved successfully.")


# --------------------------------------------------
# 9. Main pipeline
# --------------------------------------------------

def main():

    model = load_model()

    print("\nReading book...")
    text = read_book()

    print("Extracting paragraphs and sections...")
    paragraphs = extract_paragraphs(text)

    print(f"Paragraphs extracted: {len(paragraphs)}")

    print("\nCreating chunks...")
    chunks = create_chunks(paragraphs, model.tokenizer)

    print(f"Chunks created: {len(chunks)}")

    validate_chunks(chunks)

    embeddings = generate_embeddings(model, chunks)

    print(f"Embedding shape: {embeddings.shape}")

    save_output(embeddings, chunks)

    print("\nEmbedding pipeline completed.")


if __name__ == "__main__":
    main()
