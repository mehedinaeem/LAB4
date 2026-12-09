"""Ten numbered NLP laboratory exercises.

Run one exercise: python3 nlp_exercises.py 1
Run exercises 1–8: python3 nlp_exercises.py all
Run ASR on your recording: python3 nlp_exercises.py 10 --audio speech.wav

Install all libraries:
    python3 -m pip install nltk pyttsx3 SpeechRecognition
Download NLTK data once (requires internet):
    python3 -m nltk.downloader -d ./nltk_data punkt_tab stopwords wordnet averaged_perceptron_tagger_eng cmudict
The script also searches ./nltk_data beside this file.
"""

import argparse
import math
from collections import Counter, defaultdict
from pathlib import Path


def get_nltk():
    import nltk
    nltk.data.path.insert(0, str(Path(__file__).resolve().parent / "nltk_data"))
    return nltk


# 1. Text Tokenization and Stop Word Removal
# Install: python3 -m pip install nltk
# NLTK data: punkt_tab, stopwords (see download command above).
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


# 4. Stemming Using NLTK
# Install: python3 -m pip install nltk
# No corpus download needed.
def exercise_4():
    from nltk.stem import PorterStemmer, SnowballStemmer

    porter, snowball = PorterStemmer(), SnowballStemmer("english")
    print(f"{'Word':15} {'Porter':15} Snowball")
    for word in ["playing", "played", "studies", "running", "happiness", "connection"]:
        print(f"{word:15} {porter.stem(word):15} {snowball.stem(word)}")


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


# 7. POS Ambiguity Resolution with Transition/Emission Probabilities
# Install: none; uses only Python's standard library.
# Train a small HMM and decode the complete sentence with Viterbi in log space.
def exercise_7():
    training = [
        [("I", "PRON"), ("can", "VERB"), ("fish", "VERB")],
        [("we", "PRON"), ("can", "VERB"), ("swim", "VERB")],
        [("a", "DET"), ("can", "NOUN"), ("rusts", "VERB")],
        [("the", "DET"), ("fish", "NOUN"), ("swim", "VERB")],
        [("they", "PRON"), ("fish", "VERB")],
    ]
    transitions, emissions = defaultdict(Counter), defaultdict(Counter)
    for sentence in training:
        previous = "<START>"
        for word, tag in sentence:
            transitions[previous][tag] += 1
            emissions[tag][word.lower()] += 1
            previous = tag
        transitions[previous]["<END>"] += 1
    tags = sorted(emissions)
    vocabulary = {w.lower() for s in training for w, _ in s}

    def transition(previous, tag):
        # Allowed destinations are all tags plus END.
        return (transitions[previous][tag] + 1) / (sum(transitions[previous].values()) + len(tags) + 1)

    def emission(tag, word):
        # One extra vocabulary bucket accounts for unknown words.
        return (emissions[tag][word.lower()] + 1) / (sum(emissions[tag].values()) + len(vocabulary) + 1)

    def decode(words):
        scores = {tag: (math.log(transition("<START>", tag)) + math.log(emission(tag, words[0])), [tag])
                  for tag in tags}
        for word in words[1:]:
            updated = {}
            for tag in tags:
                previous = max(tags, key=lambda p: scores[p][0] + math.log(transition(p, tag)))
                updated[tag] = (scores[previous][0] + math.log(transition(previous, tag))
                                + math.log(emission(tag, word)), scores[previous][1] + [tag])
            scores = updated
        best = max(tags, key=lambda t: scores[t][0] + math.log(transition(t, "<END>")))
        return list(zip(words, scores[best][1]))

    for tag in tags:
        print(f"P({tag} | PRON)={transition('PRON', tag):.4f}; P(can | {tag})={emission(tag, 'can'):.4f}")
    for words in [["I", "can", "fish"], ["a", "can", "rusts"]]:
        print("Resolved:", decode(words))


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


# 9. Text-to-Speech (TTS): Convert Text into Audio
# Install: python3 -m pip install pyttsx3
# Linux system dependency: sudo apt-get install espeak-ng libespeak1
# Offline synthesis; a working operating-system speech engine is required.
def exercise_9():
    import pyttsx3

    output = Path("tts_output.wav").resolve()
    engine = pyttsx3.init()
    try:
        engine.setProperty("rate", 150)
        engine.save_to_file("Hello! This is a natural language processing laboratory exercise.", str(output))
        engine.runAndWait()
    finally:
        engine.stop()
    if not output.exists() or output.stat().st_size <= 44:
        raise RuntimeError("Speech engine did not produce audio. Check your system speech backend.")
    print("Audio saved to:", output)


# 10. Automatic Speech Recognition (ASR): Convert Audio into Text
# Install: python3 -m pip install SpeechRecognition
# Input: a PCM WAV, AIFF, or native FLAC recording, such as speech.wav.
# Uses Google's online recognition service: internet is required and the audio
# is sent to that service. PyAudio is not needed for file input.
def exercise_10(audio_path):
    import speech_recognition as sr

    recognizer = sr.Recognizer()
    recognizer.operation_timeout = 30
    with sr.AudioFile(str(audio_path)) as source:
        audio = recognizer.record(source)
    try:
        print("Recognized text:", recognizer.recognize_google(audio, language="en-US"))
    except sr.UnknownValueError:
        print("Speech could not be understood. Try a clearer recording.")
    except sr.RequestError as error:
        raise RuntimeError(f"Recognition service unavailable: {error}") from error


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("exercise", choices=[str(n) for n in range(1, 11)] + ["all"])
    parser.add_argument("--audio", type=Path, default=Path("speech.wav"))
    args = parser.parse_args()
    numbers = range(1, 9) if args.exercise == "all" else [int(args.exercise)]
    for number in numbers:
        print(f"\n{'=' * 12} Exercise {number} {'=' * 12}")
        try:
            if number == 10:
                exercise_10(args.audio)
            else:
                globals()[f"exercise_{number}"]()
        except (ImportError, LookupError, OSError, RuntimeError, ValueError) as error:
            parser.exit(1, f"Exercise {number} failed: {error}\nSee the installation comments in the script.\n")


if __name__ == "__main__":
    main()
