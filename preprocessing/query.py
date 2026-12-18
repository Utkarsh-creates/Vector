
from pathlib import Path

import numpy as np
import torch
import torch.nn.functional as F

from transformers import CLIPModel, CLIPTokenizer


# --------------------------------------------------
# Configuration
# --------------------------------------------------

BASE_DIR = Path(__file__).resolve().parent
OUTPUT_DIR = BASE_DIR / "output"
QUERY_FILE = OUTPUT_DIR / "query.bin"

MODEL_NAME = "openai/clip-vit-base-patch32"


# --------------------------------------------------
# Load model
# --------------------------------------------------

def load_model():

    device = "cuda" if torch.cuda.is_available() else "cpu"

    print("Loading CLIP text encoder...")

    tokenizer = CLIPTokenizer.from_pretrained(MODEL_NAME)
    model = CLIPModel.from_pretrained(MODEL_NAME)

    model.to(device)
    model.eval()

    print(f"Model: {MODEL_NAME}")
    print(f"Device: {device}")

    return tokenizer, model, device


# --------------------------------------------------
# Generate text embedding
# --------------------------------------------------

def generate_embedding(query, tokenizer, model, device):

    inputs = tokenizer(
        query,
        return_tensors="pt",
        padding=True,
        truncation=True,
        max_length=77
    )

    inputs = {
        key: value.to(device)
        for key, value in inputs.items()
    }

    with torch.inference_mode():

        text_outputs = model.text_model(
            input_ids=inputs["input_ids"],
            attention_mask=inputs["attention_mask"]
        )

        pooled_output = text_outputs.pooler_output

        features = model.text_projection(pooled_output)

        features = F.normalize(
            features,
            p=2,
            dim=1
        )

    embedding = (
        features[0]
        .cpu()
        .numpy()
        .astype("<f4")
    )

    return embedding


# --------------------------------------------------
# Save query.bin
# --------------------------------------------------

def save_embedding(embedding):

    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)

    with open(QUERY_FILE, "wb") as file:
        file.write(embedding.tobytes())

    print("\nQuery embedding saved.")
    print(f"File: {QUERY_FILE}")
    print(f"Dimensions: {len(embedding)}")
    print(f"Size: {QUERY_FILE.stat().st_size} bytes")


# --------------------------------------------------
# Main
# --------------------------------------------------

def main():

    tokenizer, model, device = load_model()

    print("\nText-to-image search")
    print("--------------------")

    query = input("Enter your search query: ").strip()

    if not query:
        print("Query cannot be empty.")
        return

    embedding = generate_embedding(
        query,
        tokenizer,
        model,
        device
    )

    if not np.isfinite(embedding).all():
        raise ValueError("Query embedding contains invalid values.")

    save_embedding(embedding)


if __name__ == "__main__":
    main()
