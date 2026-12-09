# Run: python3 8.grapheme_to_phoneme.py
# Download data: python3 -m nltk.downloader -d ./nltk_data cmudict

from pathlib import Path


def get_nltk():
    import nltk
    nltk.data.path.insert(0, str(Path(__file__).resolve().parent / "nltk_data"))
    return nltk


# 8. Grapheme-to-Phoneme (G2P) Conversion
# Install: python3 -m pip install nltk
# NLTK data: cmudict.
# Dictionary-based G2P: ARPAbet output; cannot predict unseen words.
# Digits indicate lexical stress: 0=unstressed, 1=primary, 2=secondary.
def exercise_8():
    nltk = get_nltk()
    from nltk.corpus import cmudict

    pronunciations = cmudict.dict()
    for word in nltk.tokenize.wordpunct_tokenize("Hello world, this is speech."):
        if not word.isalpha():
            continue
        variants = pronunciations.get(word.lower())
        print(word, "->", " / ".join(" ".join(v) for v in variants) if variants else "[unknown word]")


if __name__ == "__main__":
    exercise_8()
