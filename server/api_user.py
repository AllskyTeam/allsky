#!/usr/bin/env python3
"""Manage API users, e.g., a read-only user for Home Assistant.

Usage: api_user.py add USER [--full] | passwd USER | delete USER | list

The password is generated and shown once.  Run it as the Allsky user:
    ${ALLSKY_HOME}/venv/bin/python ${ALLSKY_HOME}/server/api_user.py add homeassistant
"""
import argparse
import json
import os
import re
import secrets
import sqlite3
import sys
from pathlib import Path

home = os.environ.get("ALLSKY_HOME") or str(Path(__file__).resolve().parent.parent)
os.environ["ALLSKY_HOME"] = home
variables = Path(home) / "variables.json"
if variables.is_file():
    for key, value in json.loads(variables.read_text(encoding="utf-8")).items():
        os.environ.setdefault(key, "" if value is None else str(value))

import bcrypt
from modules.auth_utils import DEFAULT_AUTH_USERNAME, get_db_path, get_full_permissions, init_auth_db

READ_ONLY = {"allsky": ["read"]}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("command", choices=["add", "passwd", "delete", "list"])
    parser.add_argument("user", nargs="?")
    parser.add_argument("--full", action="store_true", help="with 'add': allow everything, not just reading")
    args = parser.parse_args()

    init_auth_db()
    conn = sqlite3.connect(get_db_path())
    try:
        if args.command == "list":
            for name, perms in conn.execute("SELECT username, permissions FROM users ORDER BY username"):
                print(f"{name}\t{perms}")
            return 0

        if not args.user or not re.fullmatch(r"[A-Za-z0-9._-]{1,32}", args.user):
            parser.error("USER must be 1-32 letters, digits, '.', '_' or '-'")
        exists = conn.execute("SELECT 1 FROM users WHERE username = ?", (args.user,)).fetchone()

        if args.command == "delete":
            if args.user == DEFAULT_AUTH_USERNAME:
                parser.error(f"'{DEFAULT_AUTH_USERNAME}' is the built-in user")
            conn.execute("DELETE FROM users WHERE username = ?", (args.user,))
            print(f"Deleted '{args.user}'." if exists else f"No user '{args.user}'.")
        else:
            if args.command == "add" and exists:
                parser.error(f"'{args.user}' already exists; use 'passwd' to change the password")
            if args.command == "passwd" and not exists:
                parser.error(f"No user '{args.user}'")
            password = secrets.token_urlsafe(24)
            hashed = bcrypt.hashpw(password.encode(), bcrypt.gensalt()).decode()
            if args.command == "add":
                perms = get_full_permissions() if args.full else READ_ONLY
                conn.execute("INSERT INTO users (username, password, permissions) VALUES (?, ?, ?)",
                             (args.user, hashed, json.dumps(perms)))
            else:
                conn.execute("UPDATE users SET password = ? WHERE username = ?", (hashed, args.user))
            print(f"User: {args.user}\nPassword: {password}")
        conn.commit()
    finally:
        conn.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
