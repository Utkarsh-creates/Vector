
from pathlib import Path
import json
import struct

import numpy as np


# --------------------------------------------------
# 1. Configuration
# --------------------------------------------------

BASE_DIR = Path(__file__).resolve().parent
INPUT_DIR = BASE_DIR / "output"

EMBEDDINGS_FILE = INPUT_DIR / "embeddings.npy"
MANIFEST_FILE = INPUT_DIR / "manifest.json"

OUTPUT_FILE = INPUT_DIR / "frankenstein.vec"

# 8-byte file identifier
MAGIC = b"VECTR001"

# Binary format version
VERSION = 1

# Data type identifier: 1 = float32
DTYPE_FLOAT32 = 1


# --------------------------------------------------
# 2. Load and validate embeddings
# --------------------------------------------------

def load_embeddings():

    if not EMBEDDINGS_FILE.exists():
        raise FileNotFoundError(EMBEDDINGS_FILE)

    if not MANIFEST_FILE.exists():
        raise FileNotFoundError(MANIFEST_FILE)

    embeddings = np.load(EMBEDDINGS_FILE)
    
    with open(MANIFEST_FILE, "r", encoding="utf-8") as file:
        manifest = json.load(file)

    if embeddings.ndim != 2:
        raise ValueError("Embeddings must be a 2D matrix.")

    records, dimensions = embeddings.shape

    if records != manifest["records"]:
        raise ValueError("Record count does not match manifest.")

    if dimensions != manifest["dimensions"]:
        raise ValueError("Dimensions do not match manifest.")

    if manifest["dtype"] != "float32":
        raise ValueError("Only float32 embeddings are supported.")

    if not np.isfinite(embeddings).all():
        raise ValueError("Embeddings contain NaN or infinity.")

    print(f"Loaded embeddings: {records} records")
    print(f"Dimensions: {dimensions}")

    return embeddings, records, dimensions


# --------------------------------------------------
# 3. Export VECTOR binary file
# --------------------------------------------------

def export_vec(embeddings, records, dimensions):

    # Ensure little-endian float32 representation.
    embeddings = np.asarray(embeddings, dtype="<f4", order="C")

    with open(OUTPUT_FILE, "wb") as file:

        # Header
        file.write(MAGIC)

        file.write(struct.pack("<I", VERSION))
        file.write(struct.pack("<I", dimensions))
        file.write(struct.pack("<Q", records))
        file.write(struct.pack("<I", DTYPE_FLOAT32))

        # Vector payload
        file.write(embeddings.tobytes(order="C"))

    print("\nVECTOR file exported successfully.")
    print(f"Output: {OUTPUT_FILE}")
    print(f"File size: {OUTPUT_FILE.stat().st_size:,} bytes")


# --------------------------------------------------
# 4. Main
# --------------------------------------------------

def main():

    print("Loading embeddings...")

    embeddings, records, dimensions = load_embeddings()

    print("\nExporting .vec file...")

    export_vec(embeddings, records, dimensions)


if __name__ == "__main__":
    main()
