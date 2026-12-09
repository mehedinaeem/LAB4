# Run: python3 3.word_sense_disambiguation.py
# Download data: python3 -m nltk.downloader -d ./nltk_data punkt_tab wordnet

from pathlib import Path


def get_nltk():
    import nltk
    nltk.data.path.insert(0, str(Path(__file__).resolve().parent / "nltk_data"))
    return nltk


# 3. Word Sense Disambiguation (WSD), using the Lesk algorithm
# Install: python3 -m pip install nltk
# NLTK data: punkt_tab, wordnet.
def exercise_3():
    nltk = get_nltk()
    from nltk.wsd import lesk

    sentence = "I went to the bank to deposit money into my savings account."
    sense = lesk(nltk.word_tokenize(sentence.lower()), "bank", pos="n")
    print("Sentence:", sentence)
    if sense:
        print("Predicted sense:", sense.name())
        print("Definition:", sense.definition())
    else:
        print("No sense found.")
    print("Lesk uses word overlap; its prediction can be incorrect.")


if __name__ == "__main__":
    exercise_3()
