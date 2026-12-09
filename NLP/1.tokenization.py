# Run: python3 1.tokenization.py
# Download data: python3 -m nltk.downloader -d ./nltk_data punkt_tab stopwords

from pathlib import Path


def get_nltk():
    import nltk
    nltk.data.path.insert(0, str(Path(__file__).resolve().parent / "nltk_data"))
    return nltk


# 1. Text Tokenization and Stop Word Removal
# Install: python3 -m pip install nltk
# NLTK data: punkt_tab, stopwords.
def exercise_1():
    nltk = get_nltk()
    from nltk.corpus import stopwords

    text = "Natural language processing is interesting, and Python makes it easy."
    tokens = nltk.word_tokenize(text)
    stop_words = set(stopwords.words("english"))
    filtered = [w for w in tokens if w.isalpha() and w.lower() not in stop_words]
    print("Original:", text)
    print("Tokens:", tokens)
    print("Without stop words and punctuation:", filtered)


if __name__ == "__main__":
    exercise_1()
