#!/bin/bash

# --- CONFIG ---
# Replace with your ESP8266 IP Address
IP="192.168.1.XX"
# --------------

# Fetch data with 2 second timeout
VAL=$(curl -s --connect-timeout 2 http://$IP/gas)

# Check if offline
if [[ -z "$VAL" ]]; then
    echo "🚫 Offline"
    exit
fi

# Logic for MQ-135
if [ "$VAL" -lt 200 ]; then
    echo "🍃 Fresh: $VAL"
elif [ "$VAL" -lt 450 ]; then
    echo "☁️ Stale: $VAL"
else
    echo "☣️ BAD AIR: $VAL"
fi