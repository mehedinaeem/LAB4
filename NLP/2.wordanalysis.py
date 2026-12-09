# Run: python3 2.wordanalysis.py
# Download data: python3 -m nltk.downloader -d ./nltk_data wordnet

from pathlib import Path


def get_nltk():
    import nltk
    nltk.data.path.insert(0, str(Path(__file__).resolve().parent / "nltk_data"))
    return nltk


# 2. Word Analysis and Word Generation
# Install: python3 -m pip install nltk
# NLTK data: wordnet.
# Generation uses a small explicit paradigm: it is an educational rule-based
# example, not a general English morphological generator.
def exercise_2():
    get_nltk()
    from nltk.stem import WordNetLemmatizer

    lemmatizer = WordNetLemmatizer()
    for word, pos in [("cats", "n"), ("studies", "v"), ("running", "v"), ("went", "v")]:
        print(f"Analysis: {word:8} -> lemma={lemmatizer.lemmatize(word, pos)}, POS={pos}")

    def generate(lemma, feature):
        irregular = {("go", "past"): "went", ("run", "past"): "ran"}
        if (lemma, feature) in irregular:
            return irregular[lemma, feature]
        if feature == "plural" or feature == "third_person":
            if lemma.endswith("y") and lemma[-2:] not in ("ay", "ey", "iy", "oy", "uy"):
                return lemma[:-1] + "ies"
            return lemma + ("es" if lemma.endswith(("s", "sh", "ch", "x", "z")) else "s")
        if feature == "past":
            if lemma.endswith("y") and lemma[-2:] not in ("ay", "ey", "iy", "oy", "uy"):
                return lemma[:-1] + "ied"
            return lemma + ("d" if lemma.endswith("e") else "ed")
        raise ValueError("Unsupported feature")

    for lemma, feature in [("cat", "plural"), ("study", "third_person"),
                           ("play", "past"), ("go", "past")]:
        print(f"Generation: {lemma} + {feature} -> {generate(lemma, feature)}")


if __name__ == "__main__":
    exercise_2()
