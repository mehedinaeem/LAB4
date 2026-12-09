# Problem 1: Text cleaning and normalization.
# Libraries: re, unicodedata, datetime (included with Python).
# Download/install: none.
# Run: python3 group-1/1.text_cleaning_normalization.py
# Policy: preserve names, phone digits, and date information; normalize Unicode,
# whitespace, case, and valid DD-MM-YYYY dates to YYYY-MM-DD.
# Keep punctuation inside dates; remove other punctuation after expanding Dr.

import re
import unicodedata
from datetime import datetime


def clean_and_normalize(text):
    if not isinstance(text, str):
        raise TypeError("Text must be a string.")
    text = unicodedata.normalize("NFKC", text).lower()
    text = re.sub(r"\bdr\.(?=\s|$)", "doctor", text)

    def normalize_date(match):
        # Reject impossible dates rather than silently changing their meaning.
        return datetime.strptime(match.group(), "%d-%m-%Y").strftime("%Y-%m-%d")

    text = re.sub(r"\b[0-9]{2}-[0-9]{2}-[0-9]{4}\b", normalize_date, text)
    text = re.sub(r"[^\w\s-]", " ", text)
    return " ".join(text.split())


if __name__ == "__main__":
    text = (
        "Hello, this is Dr. Das. My phone number is 01721000123, "
        "and my date of birth is 19-11-1980."
    )
    print("Original text:", text)
    print("Cleaned and normalized text:", clean_and_normalize(text))
