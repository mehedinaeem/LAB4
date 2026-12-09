# Run: python3 10.speech_to_text.py --audio speech.wav

import argparse
from pathlib import Path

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


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Convert an audio recording into text.")
    parser.add_argument("--audio", type=Path, default=Path("speech.wav"))
    args = parser.parse_args()
    exercise_10(args.audio)
