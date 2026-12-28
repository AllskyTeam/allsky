import os
import json
import re
import sys
import logging
import threading
import time

logger = logging.getLogger(__name__)

VARIABLES_CACHE_SECONDS = 3
IMAGE_TYPES = ("jpg", "jpeg", "png")
KEOGRAM_DAYS = 30

_variables_lock = threading.Lock()
_variables_cache = {}

def get_allsky_status():
    base_path = os.getenv('ALLSKY_HOME')
    if not base_path:
        raise EnvironmentError("ALLSKY_HOME environment variable is not set.")

    file_path = os.path.join(base_path, 'config', 'status.json')

    if not os.path.exists(file_path):
        raise FileNotFoundError(f"status.json not found at: {file_path}")

    status = {
        'allsky': {},
        'modules': {},
        'debug': {}
    }
    with open(file_path, 'r') as f:
        status['allsky'] = json.load(f)

    try:
        sys.path.insert(1, '/home/pi/allsky/tmp')
        database = __import__('allskydb')
        status['modules'] = database.DataBase
    except ModuleNotFoundError as exc:
        if exc.name == 'allskydb':
            logger.debug("Allsky module status database is absent", exc_info=True)
        else:
            logger.exception("Failed to load Allsky module status")
    except Exception:
        logger.exception("Failed to load Allsky module status")
  
    try:
        sys.path.insert(1, '/home/pi/allsky/tmp')
        database = __import__('allskydebugdb')
        status['debug'] = database.DataBase
    except ModuleNotFoundError as exc:
        if exc.name == 'allskydebugdb':
            logger.debug("Allsky debug status database is absent", exc_info=True)
        else:
            logger.exception("Failed to load Allsky debug status")
    except Exception:
        logger.exception("Failed to load Allsky debug status")
    
    return status


def _coerce(value, vtype):
    if isinstance(value, str):
        text = value.strip()
        if vtype == "bool" and text.lower() in ("true", "false"):
            return text.lower() == "true"
        if vtype == "number":
            for convert in (int, float):
                try:
                    return convert(text)
                except ValueError:
                    pass
    return value


def get_allsky_variables(show_empty=False):
    """Current overlay variables, built by the same code the WebUI uses."""
    home = os.environ.get('ALLSKY_HOME')
    if not home:
        raise EnvironmentError("ALLSKY_HOME environment variable is not set.")

    with _variables_lock:
        cached = _variables_cache.get(show_empty)
        if cached and time.monotonic() - cached[0] < VARIABLES_CACHE_SECONDS:
            return cached[1]

        modules = os.path.join(os.environ.get('ALLSKY_SCRIPTS') or os.path.join(home, 'scripts'), 'modules')
        saved_path = list(sys.path)
        try:
            # get_variables() appends to sys.path on every call.
            sys.path.append(modules)
            from allskyvariables.allskyvariables import ALLSKYVARIABLES, json_safe
            engine = ALLSKYVARIABLES()
            found = json_safe(engine.get_variables(True, '', True, True))
            debug_values = engine.get_debug_variables()
        finally:
            sys.path[:] = saved_path

        variables = {}
        for key, item in found.items():
            # Values set by the capture flow are only in the debug file.
            if item.get('value') in ('', None) and key in debug_values:
                item['value'] = debug_values[key]
            if not show_empty and item.get('value') in ('', None):
                continue
            vtype = item.get('type')
            variables[key] = {
                'value': _coerce(item.get('value'), vtype),
                'type': vtype,
                'description': item.get('description', ''),
                'group': item.get('group', ''),
                'source': item.get('source', ''),
                'format': item.get('format', ''),
            }

        _variables_cache[show_empty] = (time.monotonic(), variables)
        return variables


def _read_settings():
    path = os.environ.get('ALLSKY_SETTINGS_FILE') or os.path.join(os.environ['ALLSKY_HOME'], 'config', 'settings.json')
    try:
        with open(path, 'r', encoding='utf-8') as f:
            return json.load(f)
    except (OSError, ValueError):
        return {}


def _usable_file(entry):
    return entry.is_file(follow_symlinks=False) and entry.stat().st_size > 0


def get_latest_image_path():
    """Path of the current image, or None."""
    directory = os.environ.get('ALLSKY_CURRENT_DIR') or os.path.join(os.environ['ALLSKY_HOME'], 'tmp', 'current_images')
    name = os.path.basename(str(_read_settings().get('filename') or 'image.jpg'))
    if not name or name.rsplit('.', 1)[-1].lower() not in IMAGE_TYPES:
        return None
    path = os.path.join(directory, name)
    try:
        with os.scandir(directory) as entries:
            return path if any(e.name == name and _usable_file(e) for e in entries) else None
    except OSError:
        return None


def get_latest_daily_path(kind):
    """Path of the newest keogram or startrails file, or None."""
    if kind not in ('keogram', 'startrails'):
        return None
    images = os.environ.get('ALLSKY_IMAGES') or os.path.join(os.environ['ALLSKY_HOME'], 'images')
    pattern = re.compile(rf'{kind}-\d{{8}}\.({"|".join(IMAGE_TYPES)})')
    try:
        with os.scandir(images) as entries:
            days = sorted((e.name for e in entries if e.is_dir(follow_symlinks=False) and re.fullmatch(r'\d{8}', e.name)), reverse=True)
    except OSError:
        return None

    for day in days[:KEOGRAM_DAYS]:
        directory = os.path.join(images, day, kind)
        try:
            with os.scandir(directory) as entries:
                found = [e for e in entries if pattern.fullmatch(e.name) and _usable_file(e)]
        except OSError:
            continue
        if found:
            return max(found, key=lambda e: e.stat().st_mtime).path
    return None
