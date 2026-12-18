
from pathlib import Path
import re


# --------------------------------------------------
# 1. File paths
# --------------------------------------------------

BASE_DIR = Path(__file__).resolve().parent

INPUT_FILE = BASE_DIR / "Frankenstein.txt"
OUTPUT_FILE = BASE_DIR / "Frankenstein_clean.txt"


# --------------------------------------------------
# 2. Read the original text
# --------------------------------------------------

def read_book(path):
    if not path.exists():
        raise FileNotFoundError(f"Input file not found: {path}")

    return path.read_text(encoding="utf-8-sig")


# --------------------------------------------------
# 3. Extract the actual book
# --------------------------------------------------

def extract_book(text):

    start_marker = "*** START OF THE PROJECT GUTENBERG EBOOK"
    end_marker = "*** END OF THE PROJECT GUTENBERG EBOOK"

    start = text.find(start_marker)
    end = text.find(end_marker)

    if start == -1 or end == -1 or start >= end:
        raise ValueError("Could not locate Gutenberg book markers.")

    # Move past the START marker line.
    start = text.find("\n", start)

    if start == -1:
        raise ValueError("Invalid START marker.")

    return text[start + 1:end]


# --------------------------------------------------
# 4. Clean paragraph formatting
# --------------------------------------------------

def clean_text(text):

    # Normalize Windows and old Mac line endings.
    text = text.replace("\r\n", "\n").replace("\r", "\n")

    # Split text into paragraphs using blank lines.
    paragraphs = re.split(r"\n\s*\n", text)

    cleaned_paragraphs = []

    for paragraph in paragraphs:

        # Remove leading/trailing whitespace.
        paragraph = paragraph.strip()

        if not paragraph:
            continue

        # Join hard-wrapped lines within a paragraph.
        paragraph = re.sub(r"\s*\n\s*", " ", paragraph)

        # Normalize repeated spaces.
        paragraph = re.sub(r"[ \t]+", " ", paragraph)

        cleaned_paragraphs.append(paragraph)

    # Keep one blank line between paragraphs.
    return "\n\n".join(cleaned_paragraphs)


# --------------------------------------------------
# 5. Save cleaned book
# --------------------------------------------------

def save_book(text, path):
    path.write_text(text, encoding="utf-8")
    print(f"Cleaned book saved to: {path}")


# --------------------------------------------------
# 6. Main pipeline
# --------------------------------------------------

def main():

    print("Reading book...")

    raw_text = read_book(INPUT_FILE)

    print("Extracting book content...")

    book_text = extract_book(raw_text)

    print("Cleaning paragraph formatting...")

    cleaned_text = clean_text(book_text)

    save_book(cleaned_text, OUTPUT_FILE)

    print("\nPreprocessing completed.")
    print(f"Original characters: {len(raw_text)}")
    print(f"Cleaned characters:  {len(cleaned_text)}")


if __name__ == "__main__":
    main()
