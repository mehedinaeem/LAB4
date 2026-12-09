# Problem 1: Data standardization and validation.
# Libraries: re, unicodedata, datetime (all included with Python).
# Download/install: none.
# Run: python3 group-3/1.data_standardization_validation.py
# Assumption: standardize whitespace and Unicode, and convert valid DD-MM-YYYY
# dates to ISO YYYY-MM-DD. Preserve capitalization and sentence punctuation.

import re
import unicodedata
from datetime import datetime


def standardize_and_validate(text):
    """Return standardized text and validation results for each date."""
    if not isinstance(text, str):
        raise TypeError("Text must be a string.")
    text = " ".join(unicodedata.normalize("NFKC", text).split())
    if not text:
        raise ValueError("Text cannot be empty.")

    results = []

    def replace_date(match):
        original = match.group()
        try:
            standardized = datetime.strptime(original, "%d-%m-%Y").strftime("%Y-%m-%d")
        except ValueError:
            results.append({"original": original, "valid": False, "standardized": None})
            return original
        results.append({"original": original, "valid": True, "standardized": standardized})
        return standardized

    standardized_text = re.sub(r"\b[0-9]{2}-[0-9]{2}-[0-9]{4}\b", replace_date, text)
    return standardized_text, results


if __name__ == "__main__":
    text = (
        "Welcome to Jatiya Kabi Kazi Nazrul Islam University. Our next "
        "international conference on computer science will take place on 14-11-2027."
    )
    standardized, dates = standardize_and_validate(text)
    print("Original text:", text)
    print("Standardized text:", standardized)
    print("Date validation:")
    for date in dates:
        print(f"  {date['original']} -> valid={date['valid']}, ISO date={date['standardized']}")
    print("All detected dates valid:", all(date["valid"] for date in dates))
