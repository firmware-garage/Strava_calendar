#!/usr/bin/env python3
"""
One-time Strava OAuth helper for strava-epd.

Run once on your computer (not on the ESP32) to turn a browser
authorization into the long-lived refresh token the display uses.

Usage:
  1. Create an API app at https://www.strava.com/settings/api
     - Application Name: strava-epd
     - Category: Visualisation
     - Website: http://localhost
     - Authorization Callback Domain: localhost
     Note the Client ID and Client Secret.
  2. python3 scripts/get_strava_token.py
  3. Paste your Client ID / Secret when prompted.
  4. Open the printed URL in your browser, click Authorize.
  5. Copy the full redirected URL (http://localhost/?code=...)
     back into the script when prompted.
  6. Copy the printed refresh_token into include/secrets.h
     as STRAVA_REFRESH_TOKEN.

Requires: requests  (pip install requests)
"""
import sys
import webbrowser

try:
    import requests
except ImportError:
    print("Install requests first: pip install requests")
    sys.exit(1)

print("Strava refresh-token helper for strava-epd\n")
client_id = input("Client ID: ").strip()
client_secret = input("Client Secret: ").strip()

scope = "read,activity:read_all"
auth_url = (
    "https://www.strava.com/oauth/authorize"
    f"?client_id={client_id}&response_type=code"
    f"&redirect_uri=http://localhost&approval_prompt=force&scope={scope}"
)
print("\nOpen this URL in your browser and click Authorize:")
print(auth_url)
try:
    webbrowser.open(auth_url)
except Exception:
    pass

redirect = input("\nPaste the full redirected URL (http://localhost/?code=...): ").strip()
if "code=" not in redirect:
    print("No code= found in that URL. Try again.")
    sys.exit(1)
code = redirect.split("code=")[1].split("&")[0].strip()

resp = requests.post(
    "https://www.strava.com/oauth/token",
    data={
        "client_id": client_id,
        "client_secret": client_secret,
        "code": code,
        "grant_type": "authorization_code",
    },
    timeout=30,
)
resp.raise_for_status()
data = resp.json()
print("\nSuccess. Athlete:", data.get("athlete", {}).get("firstname"),
      data.get("athlete", {}).get("lastname"))
print("\nPut this in include/secrets.h:")
print(f'#define STRAVA_REFRESH_TOKEN "{data["refresh_token"]}"')
print("\nAccess token (short-lived, you do not need to save this):")
print(data["access_token"])
