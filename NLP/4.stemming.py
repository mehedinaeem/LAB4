# Run: python3 4.stemming.py

# 4. Stemming Using NLTK
# Install: python3 -m pip install nltk
# No corpus download needed.
def exercise_4():
    from nltk.stem import PorterStemmer, SnowballStemmer

    porter, snowball = PorterStemmer(), SnowballStemmer("english")
    print(f"{'Word':15} {'Porter':15} Snowball")
    for word in ["playing", "played", "studies", "running", "happiness", "connection"]:
        print(f"{word:15} {porter.stem(word):15} {snowball.stem(word)}")


if __name__ == "__main__":
    exercise_4()
