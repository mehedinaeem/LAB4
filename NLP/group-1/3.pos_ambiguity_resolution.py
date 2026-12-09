# Problem 3: Resolve the POS ambiguity of "book" in "Read this book."
# Libraries: none; only built-in Python features are used.
# Download/install: none.
# Run: python3 group-1/3.pos_ambiguity_resolution.py
# Score = P(Target Tag | Previous Tag) * P(Word | Target Tag)


def resolve_ambiguity(prev_tag, target_word, probabilities):
    """Return (winning_tag, maximum_score), considering NOUN and VERB.

    Missing probabilities count as zero. Equal scores select NOUN first.
    """
    scores = {}
    for tag in ("NOUN", "VERB"):
        transition = probabilities.get("transitions", {}).get(prev_tag, {}).get(tag, 0.0)
        emission = probabilities.get("emissions", {}).get(tag, {}).get(target_word.lower(), 0.0)
        scores[tag] = transition * emission
    winning_tag = max(scores, key=scores.get)
    return winning_tag, scores[winning_tag]


if __name__ == "__main__":
    probabilities = {
        "transitions": {"DET": {"NOUN": 0.75, "VERB": 0.07}},
        "emissions": {"NOUN": {"book": 0.015}, "VERB": {"book": 0.003}},
    }
    print("Sentence: Read this book.")
    print("Previous word: this; previous tag: DET; target word: book")
    for tag in ("NOUN", "VERB"):
        transition = probabilities["transitions"]["DET"][tag]
        emission = probabilities["emissions"][tag]["book"]
        print(f"{tag}: {transition} * {emission} = {transition * emission:.5f}")
    print("Result:", resolve_ambiguity("DET", "book", probabilities))
    # Expected result: ('NOUN', 0.01125)
