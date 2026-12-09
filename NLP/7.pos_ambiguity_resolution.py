# Run: python3 7.pos_ambiguity_resolution.py

import math
from collections import Counter, defaultdict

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


if __name__ == "__main__":
    exercise_7()
