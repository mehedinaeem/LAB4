# Problem 2: POS tagging and readable word POS identification using NLTK.
# Install library: python3 -m pip install nltk
# Download NLTK data (once, requires internet):
# python3 -m nltk.downloader -d ./group-3/nltk_data punkt_tab averaged_perceptron_tagger_eng
# Run from the project folder: python3 group-3/2.pos_tagging.py

from pathlib import Path

import nltk

nltk.data.path.insert(0, str(Path(__file__).resolve().parent / "nltk_data"))


def readable_category(tag):
    """Map Penn Treebank tags to human-readable categories."""
    if tag.startswith("NN"):
        return "Proper Noun" if tag in ("NNP", "NNPS") else "Noun"
    if tag.startswith("VB"):
        return "Verb"
    if tag.startswith("JJ"):
        return "Adjective"
    if tag.startswith("RB"):
        return "Adverb"
    return {
        "DT": "Determiner", "PDT": "Predeterminer", "WDT": "Wh-determiner",
        "PRP": "Pronoun", "PRP$": "Possessive Pronoun",
        "WP": "Wh-pronoun", "WP$": "Possessive Wh-pronoun",
        "IN": "Preposition/Subordinating Conjunction", "CC": "Coordinating Conjunction",
        "TO": "To", "MD": "Modal Verb", "CD": "Number", "POS": "Possessive Ending",
        "EX": "Existential There", "RP": "Particle", "UH": "Interjection",
        "WRB": "Wh-adverb", ".": "Punctuation", ",": "Punctuation",
        ":": "Punctuation", "``": "Punctuation", "''": "Punctuation",
        "-LRB-": "Punctuation", "-RRB-": "Punctuation",
    }.get(tag, "Other")


def identify_word_pos(sentence):
    tokens = nltk.word_tokenize(sentence)
    return [(word, tag, readable_category(tag)) for word, tag in nltk.pos_tag(tokens)]


if __name__ == "__main__":
    sentence = (
        "Jatiya Kabi Kazi Nazrul Islam University is a beautiful public "
        "university named after our national poet."
    )
    print("Sentence:", sentence)
    print(f"\n{'Word':16} {'POS Tag':10} Category")
    print("-" * 65)
    for word, tag, category in identify_word_pos(sentence):
        print(f"{word:16} {tag:10} {category}")
