
from pathlib import Path

import numpy as np
from sentence_transformers import SentenceTransformer


# Configuration
BASE_DIR = Path(__file__).resolve().parent
OUTPUT_FILE = BASE_DIR / "output" / "query.bin"

MODEL_NAME = "sentence-transformers/all-MiniLM-L6-v2"


def main():

    query = input("Enter your search query: ").strip()

    if not query:
        print("Query cannot be empty.")
        return

    print("\nLoading embedding model...")

    model = SentenceTransformer(MODEL_NAME)

    print(f"Device: {model.device}")

    print("\nGenerating query embedding...")

    embedding = model.encode(
        [query],
        convert_to_numpy=True,
        normalize_embeddings=True
    )

    embedding = np.asarray(embedding[0], dtype="<f4")

    OUTPUT_FILE.parent.mkdir(parents=True, exist_ok=True)
    OUTPUT_FILE.write_bytes(embedding.tobytes())

    print("\nQuery embedding generated.")
    print(f"Dimensions: {embedding.shape[0]}")
    print(f"Output: {OUTPUT_FILE}")
    print(f"File size: {OUTPUT_FILE.stat().st_size} bytes")


if __name__ == "__main__":
    main()
