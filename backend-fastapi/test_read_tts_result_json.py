"""
Simple tester that reads a TTS result JSON file and validates its structure/values.
Default file: test_tts_input_result.json (in project root). You can pass a path as the
first argument to override.

Exit code: 0 on success, 1 on failure.
"""
import json
import os
import sys
from typing import Any


def validate_tts_result(data: Any) -> tuple[bool, str]:
    # Required top-level keys
    required_keys = ["test_case", "test_name", "input", "output", "status"]
    for k in required_keys:
        if k not in data:
            return False, f"Missing top-level key: {k}"

    # input.command
    if not isinstance(data["input"], dict) or "command" not in data["input"]:
        return False, "Missing or invalid 'input.command'"

    # output.text
    if not isinstance(data["output"], dict) or "text" not in data["output"]:
        return False, "Missing or invalid 'output.text'"

    # status should be non-empty
    if not data.get("status"):
        return False, "Empty 'status'"

    # Optional: check that output.text is non-empty unless command is init_pose
    cmd = data["input"].get("command")
    text = data["output"].get("text")
    if cmd == "init_pose":
        # For init_pose it's acceptable that text is None or empty
        return True, "init_pose, no text required"

    if not text:
        return False, f"No text for command '{cmd}'"

    return True, "OK"


def main():
    default = "test_tts_input_result.json"
    path = sys.argv[1] if len(sys.argv) > 1 else default

    if not os.path.isabs(path):
        # treat relative paths as relative to repo root (current working dir)
        path = os.path.join(os.getcwd(), path)

    if not os.path.exists(path):
        print(f"ERROR: JSON file not found: {path}")
        sys.exit(1)

    try:
        with open(path, "r", encoding="utf-8") as f:
            data = json.load(f)
    except Exception as e:
        print(f"ERROR: Failed to read/parse JSON: {e}")
        sys.exit(1)

    ok, msg = validate_tts_result(data)
    if ok:
        print("✅ JSON validation passed:", msg)
        print(json.dumps(data, ensure_ascii=False, indent=2))
        sys.exit(0)
    else:
        print("❌ JSON validation failed:", msg)
        print(json.dumps(data, ensure_ascii=False, indent=2))
        sys.exit(1)


if __name__ == '__main__':
    main()
