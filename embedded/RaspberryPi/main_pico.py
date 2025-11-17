import platform
import argparse
import os
import struct
import wave
from datetime import datetime
from dotenv import load_dotenv
import requests

import pvporcupine                  
from pvrecorder import PvRecorder

import pyaudio
from pydub import AudioSegment
import paho.mqtt.client as mqtt
import ssl

load_dotenv()

PLATFORM = platform.system().lower()

PICOVOICE_API_KEY = os.environ.get(f"PICOVOICE_API_KEY_{PLATFORM.upper()}")
MQTT_BROKER_HOST = os.environ.get("MQTT_BROKER_HOST")
MQTT_BROKER_PORT = int(os.environ.get("MQTT_BROKER_PORT"))
MQTT_USERNAME = os.environ.get("MQTT_USERNAME")
MQTT_SECRET = os.environ.get("MQTT_SECRET")
MQTT_TOPIC = os.environ.get("MQTT_TOPIC")

KEYWORD_PATHS = f"./tori_{PLATFORM}.ppn"
MODEL_PATH = "./porcupine_params_ko.pv"
FILE_NAME = "binary_text.txt"

API_CONNECT_URL = f"{os.environ.get('FASTAPI_URL')}"

class AudioRecorder:
    def __init__(self, filename, rate=16000, channels=1, frame_duration_ms=30, silence_timeout=1.0, max_record_seconds=30):
        self.filename = filename
        self.rate = rate
        self.channels = channels
        self.frame_duration_ms = frame_duration_ms
        self.frame_size = int(self.rate * (self.frame_duration_ms / 1000.0))
        self.frame_bytes = self.frame_size * 2 
        self.frames = []
        self.mqtt_client = None

    def record(self, duration_seconds = 2):
        p = pyaudio.PyAudio()
        stream = p.open(format=pyaudio.paInt16,
                        channels=self.channels,
                        rate=self.rate,
                        input=True,
                        frames_per_buffer=self.frame_size)
    
        print("Recording...")
        self.frames = []

        total_frames_to_record = int((self.rate / self.frame_size) * duration_seconds)

        try:
            for _ in range(total_frames_to_record):
                data = stream.read(self.frame_size, exception_on_overflow = False)
                self.frames.append(data)
        finally:
            stream.stop_stream()
            stream.close()
            p.terminate()
            print("Recording stopped.")

    def save_wav(self):
        wf = wave.open(self.filename, 'wb')
        wf.setnchannels(self.channels)
        wf.setsampwidth(2) # 16 bits
        wf.setframerate(self.rate)
        wf.writeframes(b''.join(self.frames))
        wf.close()

    def convert_to_mp3(self, mp3_filename):
        audio = AudioSegment.from_wav(self.filename)
        audio.export(mp3_filename, format="mp3")
        try:
            os.remove(self.filename)  # remove temp wav
        except OSError:
            pass
    
    def delete_mp3(self, mp3_filename):
        try:
            os.remove(mp3_filename)
        except OSError:
            pass

def get_stt_result(audio_file_path):
    with open(audio_file_path, "rb") as audio_file:
        response = requests.post(
            f"{API_CONNECT_URL}/stt-tts/speech-to-text/file",
            files={"file": audio_file}
        )
    response.raise_for_status()
    return response.json()

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--keyword_paths", nargs="+", default=None)
    parser.add_argument("--library_path", default=None)
    parser.add_argument("--sensitivities", nargs="+", type=float, default=None)
    parser.add_argument("--audio_device_index", type=int, default=-1 if PLATFORM == "windows" else 1)
    parser.add_argument("--output_path", default=None)
    parser.add_argument("--show_audio_devices", action="store_true")
    args = parser.parse_args()

    def _connect_mqtt():
        ssl_context = ssl.create_default_context()
        ssl_context.check_hostname = False
        ssl_context.verify_mode = ssl.CERT_NONE

        mqtt_client = mqtt.Client()
        mqtt_client.username_pw_set(MQTT_USERNAME, MQTT_SECRET)
        mqtt_client.tls_set_context(ssl_context)
        mqtt_client.connect(MQTT_BROKER_HOST, MQTT_BROKER_PORT)
        mqtt_client.loop_start()

        return mqtt_client

    def _publish_mqtt(message:str):
        if mqtt_client is not None:
            mqtt_client.publish(MQTT_TOPIC, message)

    if args.show_audio_devices:
        for i, device in enumerate(PvRecorder.get_available_devices()):
            print("Device %d: %s" % (i, device))
        return

    keyword_paths = args.keyword_paths if args.keyword_paths is not None else [KEYWORD_PATHS]
    if args.sensitivities is None:
        args.sensitivities = [0.5] * len(keyword_paths)
    if len(keyword_paths) != len(args.sensitivities):
        raise ValueError("Number of keywords does not match the number of sensitivities.")

    try:
        if PICOVOICE_API_KEY is None:
            raise ValueError("PICOVOICE_API_KEY environment variable is not set.")

        for kp in keyword_paths:
            if not os.path.isfile(kp):
                raise ValueError("Keyword path '%s' does not point to a file" % kp)

        porcupine = pvporcupine.create(
            access_key=PICOVOICE_API_KEY,
            library_path=args.library_path,
            model_path=MODEL_PATH,
            keyword_paths=keyword_paths,
            sensitivities=args.sensitivities,
        )
    except Exception as e:
        print("Failed to initialize Porcupine:", e)
        raise

    keywords = []
    for x in keyword_paths:
        keyword_phrase_part = os.path.basename(x).replace(".ppn", "").split("_")
        if len(keyword_phrase_part) > 6:
            keywords.append(" ".join(keyword_phrase_part[0:-6]))
        else:
            keywords.append(keyword_phrase_part[0])

    print("Porcupine version: %s" % porcupine.version)

    recorder = PvRecorder(frame_length=porcupine.frame_length, device_index=args.audio_device_index)

    mqtt_client = _connect_mqtt()
    recorder.start()

    wav_file = None
    if args.output_path is not None:
        wav_file = wave.open(args.output_path, "w")
        wav_file.setnchannels(1)
        wav_file.setsampwidth(2)
        wav_file.setframerate(16000)

    print("Listening ... (press Ctrl+C to exit)")

    try:
        while True:
            pcm = recorder.read()
            result = porcupine.process(pcm)

            if wav_file is not None:
                wav_file.writeframes(struct.pack("h" * len(pcm), *pcm))

            if result >= 0:
                print("[%s] Detected %s" % (str(datetime.now()), keywords[result]))
                audio_recorder = AudioRecorder(filename="temp.wav", rate=16000, frame_duration_ms=10)
                audio_recorder.record()
                audio_recorder.save_wav()
                mp3_filename = f"recording_{datetime.now().strftime('%Y%m%d_%H%M%S')}.mp3"
                audio_recorder.convert_to_mp3(mp3_filename)
                try:
                    stt = get_stt_result(mp3_filename)
                    
                    print("STT Result:", stt.get("text", stt))
                    _publish_mqtt(stt.get("text", stt))
                except Exception as e:
                    print("STT upload failed:", e)
                finally:
                    # audio_recorder.delete_mp3(mp3_filename)
                    print("Ready ...")
    except KeyboardInterrupt:
        print("Stopping ...")   
    finally:
        recorder.delete()
        porcupine.delete()
        if wav_file is not None:
            wav_file.close()

if __name__ == "__main__":
    main()