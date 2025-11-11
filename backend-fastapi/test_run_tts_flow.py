"""
End-to-end TTS flow tester.

This script attempts to use the real SttTtsServiceImpl (which uses OpenAIUtil)
to generate audio for a sample command. If the `openai` package or API
credentials are missing, the script falls back to generating a playable WAV
sine tone as a mock audio file.

Usage:
    python test_run_tts_flow.py

Outputs (in output_audio/):
 - real audio file when OpenAI is available
 - or mock WAV file when fallback is used
"""
import os
import sys
import json
from datetime import datetime

# helper for fallback audio generation
import wave
import math
import struct


def generate_sine_wav(filename: str, duration_s: float = 1.8, freq_hz: float = 392.0, sample_rate: int = 22050, amplitude: int = 14000):
    os.makedirs(os.path.dirname(filename), exist_ok=True)
    n_samples = int(duration_s * sample_rate)
    with wave.open(filename, 'w') as wf:
        wf.setnchannels(1)
        wf.setsampwidth(2)  # 16-bit
        wf.setframerate(sample_rate)
        for i in range(n_samples):
            t = i / sample_rate
            value = int(amplitude * math.sin(2.0 * math.pi * freq_hz * t))
            wf.writeframes(struct.pack('<h', value))


def fallback_save(command: str, text: str):
    out_dir = os.path.join(os.getcwd(), 'output_audio')
    os.makedirs(out_dir, exist_ok=True)
    ts = datetime.now().strftime('%Y%m%d_%H%M%S')
    wav_path = os.path.join(out_dir, f'tts_{command}_{ts}_mock.wav')
    generate_sine_wav(wav_path)
    print('[fallback] Generated mock WAV:', wav_path)
    return wav_path


def main():
    command = 'make_heart'

    # First, get TTS input text using TTSInputServiceImpl
    try:
        from app.services.implementation.tts_input_service_impl import TTSInputServiceImpl
    except Exception as e:
        print('ERROR importing TTSInputServiceImpl:', e)
        sys.exit(1)

    tts_input_service = TTSInputServiceImpl()
    text = tts_input_service.get_tts_input(command)
    print('Command:', command)
    print('Mapped text:', repr(text))

    if not text:
        print('No text to synthesize (init_pose or unmapped). Exiting.')
        sys.exit(0)

    # Attempt to use real SttTtsServiceImpl (which imports OpenAIUtil)
    try:
        from app.services.implementation.stt_tts_service_impl import SttTtsServiceImpl
        # instantiate with Settings if available
        try:
            from app.core.load_settings import Settings
            settings = Settings()
        except Exception:
            settings = None

        # create service (logger optional)
        stt_tts_service = SttTtsServiceImpl(settings, logger=None)

        print('[run] Calling real TTS service (OpenAI)...')
        audio_bytes = stt_tts_service.text_to_speech(text)

        if not isinstance(audio_bytes, (bytes, bytearray)):
            print('[run] Unexpected audio result type:', type(audio_bytes))
            # fallback
            wav_path = fallback_save(command, text)
            result = {'status': 'fallback', 'file': wav_path}
        else:
            # save bytes to file (use .mp3 extension - actual format depends on API)
            out_dir = os.path.join(os.getcwd(), 'output_audio')
            os.makedirs(out_dir, exist_ok=True)
            ts = datetime.now().strftime('%Y%m%d_%H%M%S')
            out_file = os.path.join(out_dir, f'tts_{command}_{ts}.mp3')
            with open(out_file, 'wb') as f:
                f.write(audio_bytes)
            print('[run] Saved audio file:', out_file)
            result = {'status': 'ok', 'file': out_file, 'size': len(audio_bytes)}

    except ModuleNotFoundError as e:
        # likely openai not installed -> fallback
        print('[warning] Real TTS not available (ModuleNotFoundError):', e)
        wav_path = fallback_save(command, text)
        result = {'status': 'fallback', 'file': wav_path}
    except Exception as e:
        # any other error (e.g., missing credentials) -> fallback
        print('[warning] Real TTS failed:', e)
        wav_path = fallback_save(command, text)
        result = {'status': 'fallback', 'file': wav_path}

    # save summary
    out_summary = os.path.join(os.getcwd(), 'output_audio', f'tts_run_summary_{datetime.now().strftime("%Y%m%d_%H%M%S")}.json')
    with open(out_summary, 'w', encoding='utf-8') as f:
        json.dump({'command': command, 'text': text, 'result': result}, f, ensure_ascii=False, indent=2)

    print('\nSummary saved to:', out_summary)
    print(json.dumps({'command': command, 'text': text, 'result': result}, ensure_ascii=False, indent=2))


if __name__ == '__main__':
    main()
