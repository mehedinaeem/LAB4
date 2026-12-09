# Run: python3 5.pos_tagging.py
# Download data: python3 -m nltk.downloader -d ./nltk_data punkt_tab averaged_perceptron_tagger_eng

from pathlib import Path


def get_nltk():
    import nltk
    nltk.data.path.insert(0, str(Path(__file__).resolve().parent / "nltk_data"))
    return nltk


# 5. POS Tagging and Word POS Identification
# Install: python3 -m pip install nltk
# NLTK data: punkt_tab, averaged_perceptron_tagger_eng.
def exercise_5():
    nltk = get_nltk()
    tagged = nltk.pos_tag(nltk.word_tokenize("The clever student writes Python programs."))
    print("Word / Penn Treebank POS tag:")
    for word, tag in tagged:
        print(f"{word:12} {tag}")
    target = "writes"
    print("POS of", target, ":", [tag for word, tag in tagged if word == target])


if __name__ == "__main__":
    exercise_5()
