# Problem 2: Generate sample audio, then transcribe the actual audio.
# Sample generation library: python3 -m pip install gTTS
# Default Whisper ASR library: python3 -m pip install openai-whisper
# Optional Google ASR library: python3 -m pip install SpeechRecognition
# System dependency for both paths (Ubuntu/Debian): sudo apt-get install ffmpeg
# No NLTK data needed. Whisper downloads its model on the first run.
# gTTS requires internet and sends text to Google. Whisper transcribes locally.
# The optional Google recognition path requires internet and sends audio to Google.
# Run Whisper: python3 group-1/2.automatic_speech_recognition.py
# Run Google: python3 group-1/2.automatic_speech_recognition.py --engine google
# Use an existing recording: add --audio path/to/recording.wav
# Reference: https://github.com/openai/whisper
# Reference: https://gtts.readthedocs.io/en/latest/

import argparse
import shutil
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory


SAMPLE_TEXT = "I am a student of Computer Science and Engineering. My session is 2021-22."


def generate_sample_audio(output_path):
    from gtts import gTTS

    gTTS(text=SAMPLE_TEXT, lang="en", timeout=30).save(str(output_path))
    return output_path


def transcribe_audio(audio_path, engine="whisper", model_name="base.en"):
    if engine == "whisper":
        import whisper

        model = whisper.load_model(model_name, device="cpu")
        result = model.transcribe(str(audio_path), language="en", fp16=False)
        return result["text"].strip()
    if engine != "google":
        raise ValueError("Engine must be 'whisper' or 'google'.")

    import speech_recognition as sr

    recognizer = sr.Recognizer()
    recognizer.operation_timeout = 30
    # Decode any supported source to PCM WAV for SpeechRecognition.AudioFile.
    with TemporaryDirectory() as temporary:
        wav_path = Path(temporary) / "recording.wav"
        subprocess.run(
            ["ffmpeg", "-y", "-loglevel", "error", "-i", str(audio_path),
             "-ac", "1", "-ar", "16000", "-c:a", "pcm_s16le", str(wav_path)],
            check=True,
        )
        with sr.AudioFile(str(wav_path)) as source:
            audio = recognizer.record(source)
    try:
        return recognizer.recognize_google(audio, language="en-US")
    except sr.UnknownValueError as error:
        raise RuntimeError("Could not understand the speech in the recording.") from error
    except sr.RequestError as error:
        raise RuntimeError(f"Google recognition request failed: {error}") from error


def main():
    parser = argparse.ArgumentParser(description="Generate sample speech and transcribe it.")
    parser.add_argument("--engine", choices=("whisper", "google"), default="whisper")
    parser.add_argument("--model", default="base.en", help="Whisper model name")
    parser.add_argument("--audio", type=Path, help="Existing audio; omit to generate sample speech")
    args = parser.parse_args()
    if not shutil.which("ffmpeg"):
        parser.exit(1, "Install FFmpeg first; see the installation comments above.\n")
    try:
        if args.audio is None:
            audio_path = Path(__file__).resolve().parent / "sample_audio.mp3"
            generate_sample_audio(audio_path)
            print("Original text:", SAMPLE_TEXT)
        else:
            audio_path = args.audio.resolve()
        if not audio_path.is_file():
            raise FileNotFoundError(f"Audio file not found: {audio_path}")
        print("Audio file:", audio_path)
        print("Transcribed text:", transcribe_audio(audio_path, args.engine, args.model))
        print("Transcription may differ in punctuation or the formatting of session numbers.")
    except (ImportError, OSError, RuntimeError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"ASR failed: {error}\nSee installation comments above.\n")


if __name__ == "__main__":
    main()
