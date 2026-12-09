# Run: python3 9.text_to_speech.py

from pathlib import Path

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


if __name__ == "__main__":
    exercise_9()
