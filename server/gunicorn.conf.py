# Gunicorn settings for the Allsky API server.
import json
import os
from pathlib import Path

PORT = 8090


def remote_access_enabled() -> bool:
    home = os.environ.get("ALLSKY_HOME", "")
    path = Path(os.environ.get("ALLSKY_SETTINGS_FILE") or Path(home) / "config/settings.json")
    try:
        with path.open("r", encoding="utf-8") as f:
            return json.load(f).get("apiserverremoteaccess") is True
    except (OSError, ValueError, AttributeError):
        return False


bind = f"{'0.0.0.0' if remote_access_enabled() else '127.0.0.1'}:{PORT}"
