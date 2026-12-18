
from pathlib import Path
import json
import struct

import numpy as np
import torch

from datasets import load_dataset, concatenate_datasets
from transformers import CLIPModel, CLIPProcessor


# --------------------------------------------------
# Configuration
# --------------------------------------------------

BASE_DIR = Path(__file__).resolve().parent
OUTPUT_DIR = BASE_DIR / "output"
IMAGE_DIR = OUTPUT_DIR / "images"

DATASET_NAME = "jxie/flickr8k"
DATASET_SPLITS = ["train", "validation", "test"]

MODEL_NAME = "openai/clip-vit-base-patch32"

BATCH_SIZE = 32

MAGIC = b"VECTR001"
VERSION = 1
DTYPE_FLOAT32 = 1


# --------------------------------------------------
# Dataset
# --------------------------------------------------

def load_images():
    print("Downloading/loading Flickr8k dataset...")

    dataset_dict = load_dataset(DATASET_NAME)

    datasets = [
        dataset_dict[split]
        for split in DATASET_SPLITS
    ]

    dataset = concatenate_datasets(datasets)

    print(f"Dataset: {DATASET_NAME}")
    print(f"Splits: {', '.join(DATASET_SPLITS)}")
    print(f"Total images: {len(dataset)}")

    return dataset


# --------------------------------------------------
# CLIP model
# --------------------------------------------------

def load_model():
    print("\nLoading CLIP model...")

    device = "cuda" if torch.cuda.is_available() else "cpu"

    processor = CLIPProcessor.from_pretrained(
        MODEL_NAME,
        use_fast=False
    )

    model = CLIPModel.from_pretrained(MODEL_NAME)

    model.to(device)
    model.eval()

    print(f"Model: {MODEL_NAME}")
    print(f"Device: {device}")

    if device == "cuda":
        print(f"GPU: {torch.cuda.get_device_name(0)}")

    return model, processor, device


# --------------------------------------------------
# Image embeddings
# --------------------------------------------------

def generate_embeddings(dataset, model, processor, device):

    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)
    IMAGE_DIR.mkdir(parents=True, exist_ok=True)

    all_embeddings = []
    metadata = []

    total_images = len(dataset)

    print("\nGenerating image embeddings...")

    for start in range(0, total_images, BATCH_SIZE):

        end = min(start + BATCH_SIZE, total_images)

        rows = dataset[start:end]

        batch_images = []

        # ------------------------------------------
        # Load and save images
        # ------------------------------------------

        for index in range(start, end):

            row_index = index - start

            image = rows["image"][row_index].convert("RGB")

            image_filename = f"flickr8k_{index:06d}.jpg"
            image_path = IMAGE_DIR / image_filename

            image.save(
                image_path,
                format="JPEG",
                quality=95
            )

            batch_images.append(image)

            captions = [
                rows[f"caption_{i}"][row_index]
                for i in range(5)
            ]

            metadata.append({
                "vector_id": index + 1,
                "image_file": f"images/{image_filename}",
                "captions": captions
            })

        # ------------------------------------------
        # Preprocess images
        # ------------------------------------------

        inputs = processor(
            images=batch_images,
            return_tensors="pt"
        )

        pixel_values = inputs["pixel_values"].to(device)

        # ------------------------------------------
        # CLIP vision encoder
        # ------------------------------------------

        with torch.inference_mode():

            vision_outputs = model.vision_model(
                pixel_values=pixel_values
            )

            pooled_output = vision_outputs.pooler_output

            features = model.visual_projection(
                pooled_output
            )

            # Normalize embeddings for cosine similarity
            features = torch.nn.functional.normalize(
                features,
                p=2,
                dim=1
            )

        embeddings = (
            features
            .cpu()
            .numpy()
            .astype(np.float32)
        )

        all_embeddings.append(embeddings)

        print(f"Processed {end}/{total_images} images")

    embeddings = np.concatenate(
        all_embeddings,
        axis=0
    )

    return embeddings, metadata


# --------------------------------------------------
# VECTOR .vec export
# --------------------------------------------------

def export_vec(embeddings):

    records, dimensions = embeddings.shape

    embeddings = np.asarray(
        embeddings,
        dtype="<f4",
        order="C"
    )

    output_file = OUTPUT_DIR / "flickr8k.vec"

    with open(output_file, "wb") as file:

        # Header
        file.write(MAGIC)
        file.write(struct.pack("<I", VERSION))
        file.write(struct.pack("<I", dimensions))
        file.write(struct.pack("<Q", records))
        file.write(struct.pack("<I", DTYPE_FLOAT32))

        # Vector payload
        file.write(
            embeddings.tobytes(order="C")
        )

    print("\nVECTOR file exported.")
    print(f"Records: {records}")
    print(f"Dimensions: {dimensions}")
    print(f"File size: {output_file.stat().st_size:,} bytes")


# --------------------------------------------------
# Metadata
# --------------------------------------------------

def save_metadata(metadata):

    metadata_file = OUTPUT_DIR / "metadata.jsonl"

    with open(
        metadata_file,
        "w",
        encoding="utf-8"
    ) as file:

        for record in metadata:

            file.write(
                json.dumps(
                    record,
                    ensure_ascii=False
                ) + "\n"
            )

    print(f"Metadata saved: {metadata_file}")


# --------------------------------------------------
# Manifest
# --------------------------------------------------

def save_manifest(embeddings):

    records, dimensions = embeddings.shape

    manifest = {
        "dataset": DATASET_NAME,
        "splits": DATASET_SPLITS,
        "model": MODEL_NAME,
        "records": int(records),
        "dimensions": int(dimensions),
        "dtype": "float32",
        "normalized": True,
        "metric": "cosine_similarity",
        "vector_format": "VECTR001"
    }

    manifest_file = OUTPUT_DIR / "manifest.json"

    with open(
        manifest_file,
        "w",
        encoding="utf-8"
    ) as file:

        json.dump(
            manifest,
            file,
            indent=4
        )

    print("Manifest saved.")


# --------------------------------------------------
# Main
# --------------------------------------------------

def main():

    dataset = load_images()

    model, processor, device = load_model()

    embeddings, metadata = generate_embeddings(
        dataset,
        model,
        processor,
        device
    )

    print(f"\nEmbedding shape: {embeddings.shape}")

    if not np.isfinite(embeddings).all():
        raise ValueError(
            "Embeddings contain invalid values."
        )

    export_vec(embeddings)

    save_metadata(metadata)

    save_manifest(embeddings)

    print("\nImage embedding pipeline completed.")


if __name__ == "__main__":
    main()
