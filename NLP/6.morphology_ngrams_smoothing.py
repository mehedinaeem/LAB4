# Run: python3 6.morphology_ngrams_smoothing.py
# Download data: python3 -m nltk.downloader -d ./nltk_data wordnet

from pathlib import Path


def get_nltk():
    import nltk
    nltk.data.path.insert(0, str(Path(__file__).resolve().parent / "nltk_data"))
    return nltk


# 6. Morphological Analysis, N-Grams, and Add-One Smoothing
# Install: python3 -m pip install nltk
# NLTK data: wordnet. Training text is already split into tokens.
def exercise_6():
    get_nltk()
    from nltk.stem import WordNetLemmatizer
    from nltk.util import ngrams
    from nltk.lm import MLE, Laplace
    from nltk.lm.preprocessing import padded_everygram_pipeline

    lemma = WordNetLemmatizer()
    # POS is supplied because morphological analysis depends on grammatical role.
    for word, pos in [("children", "n"), ("cars", "n"), ("running", "v"), ("better", "a")]:
        print(f"Morphology: {word} ({pos}) -> {lemma.lemmatize(word, pos)}")
    corpus = ["I love natural language processing".lower().split(),
              "I love Python".lower().split(), "I enjoy language processing".lower().split()]
    for order in (1, 2, 3):
        print(f"{order}-grams:", list(ngrams(corpus[0], order)))
    for model in (MLE(2), Laplace(2)):
        train, vocabulary = padded_everygram_pipeline(2, corpus)
        model.fit(train, vocabulary)
        print(f"{type(model).__name__}: P(python | enjoy) = {model.score('python', ['enjoy']):.6f}")
    print("Add-one smoothing assigns positive probability to an unseen bigram.")


if __name__ == "__main__":
    exercise_6()
