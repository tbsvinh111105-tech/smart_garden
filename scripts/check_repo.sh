#!/usr/bin/env bash
set -euo pipefail

required=(
  "VuonThongMinh.ino"
  "Config.h"
  "Secrets.example.h"
  "Globals.h"
  "Globals.cpp"
  "Sensors.h"
  "Sensors.cpp"
  "DeviceControl.h"
  "DeviceControl.cpp"
  "CurrentProtection.h"
  "CurrentProtection.cpp"
  "BlynkHandlers.h"
  "BlynkHandlers.cpp"
  "Utils.h"
  "Utils.cpp"
  "Debug.h"
  "Debug.cpp"
  "README.md"
  "LICENSE"
)

for file in "${required[@]}"; do
  if [[ ! -f "$file" ]]; then
    echo "Missing required file: $file" >&2
    exit 1
  fi
done

if [[ -f "Secrets.h" ]]; then
  echo "Secrets.h exists. Do not commit it to GitHub." >&2
  exit 1
fi

# Lightweight credential hygiene checks.
if grep -nE '#define[[:space:]]+BLYNK_AUTH_TOKEN[[:space:]]+"' Config.h | grep -v 'YOUR_BLYNK_AUTH_TOKEN' >/tmp/vuon_secret_check.txt; then
  cat /tmp/vuon_secret_check.txt >&2
  echo "Potential hard-coded Blynk token found in Config.h." >&2
  exit 1
fi

if grep -nE '#define[[:space:]]+WIFI_PASS[[:space:]]+"' Config.h | grep -v 'YOUR_WIFI_PASSWORD' >/tmp/vuon_secret_check.txt; then
  cat /tmp/vuon_secret_check.txt >&2
  echo "Potential hard-coded WiFi password found in Config.h." >&2
  exit 1
fi

echo "Repository checks passed."
