"""
Real OpenAI TTS test (no fallback).

This script maps a command to text using `TTSInputServiceImpl` then calls
`SttTtsServiceImpl.text_to_speech()` which uses `OpenAIUtil` to request TTS.

Requirements:
 - `pip install -r requirements/base.txt` (openai must be installed)
 - Populate `.env` with `APP_GMS_API_KEY` and `APP_GMS_API_URL` (or equivalent env vars)

Usage:
    python test_run_tts_real.py

If OpenAI or credentials are missing, the script will exit with an error.
"""
import os
import sys
import json
from datetime import datetime


def main():
    command = 'make_heart'

    # Load TTS input mapping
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

    # Use real SttTtsServiceImpl (which depends on OpenAIUtil)
    try:
        from app.services.implementation.stt_tts_service_impl import SttTtsServiceImpl
    except ModuleNotFoundError as e:
        print('[ERROR] Required package missing:', e)
        print('Please install dependencies (e.g. `pip install -r requirements/base.txt`) and try again.')
        sys.exit(1)
    except Exception as e:
        print('[ERROR] Failed to import SttTtsServiceImpl:', e)
        sys.exit(1)

    # Load settings (will read .env with APP_ prefix)
    try:
        from app.core.load_settings import load_settings
        settings = load_settings()
    except Exception as e:
        print('[ERROR] Failed to load settings:', e)
        sys.exit(1)

    # Instantiate service and call TTS
    try:
        stt_tts_service = SttTtsServiceImpl(settings, logger=None)
        print('[run] Calling real TTS service (OpenAI)...')
        audio_bytes = stt_tts_service.text_to_speech(text)
    except Exception as e:
        print('[ERROR] TTS generation failed:', e)
        sys.exit(1)

    if not isinstance(audio_bytes, (bytes, bytearray)):
        print('[ERROR] TTS did not return bytes. Got type:', type(audio_bytes))
        sys.exit(1)

    # Save audio bytes to file
    out_dir = os.path.join(os.getcwd(), 'output_audio')
    os.makedirs(out_dir, exist_ok=True)
    ts = datetime.now().strftime('%Y%m%d_%H%M%S')
    out_file = os.path.join(out_dir, f'tts_{command}_{ts}.mp3')
    with open(out_file, 'wb') as f:
        f.write(audio_bytes)

    result = {'status': 'ok', 'file': out_file, 'size': len(audio_bytes)}

    # save summary
    out_summary = os.path.join(out_dir, f'tts_run_summary_{datetime.now().strftime("%Y%m%d_%H%M%S")}.json')
    with open(out_summary, 'w', encoding='utf-8') as f:
        json.dump({'command': command, 'text': text, 'result': result}, f, ensure_ascii=False, indent=2)

    print('\nSaved audio file:', out_file)
    print('Summary saved to:', out_summary)
    print(json.dumps({'command': command, 'text': text, 'result': result}, ensure_ascii=False, indent=2))


if __name__ == '__main__':
    main()
