#!/bin/bash

# ===============================
# Pipeline Startup Script
# ===============================

# Config
BRIDGE_DIR="mqtt-bridge-0.1.0"
CONFIG_FILE="$BRIDGE_DIR/config/application.properties"
RULES_FILE="$BRIDGE_DIR/config/topic-mapping-rules.json"
RUN_SCRIPT="$BRIDGE_DIR/bin/mqtt_bridge_run.sh"
DELAY=5   # seconds to wait between steps

echo "=== Starting pipeline setup ==="

# Step 1: Start Docker containers
echo "[INFO] Running: docker compose up -d"
docker compose up -d
if [ $? -eq 0 ]; then
    echo "[SUCCESS] Docker containers started successfully."
else
    echo "[ERROR] Failed to start Docker containers. Check docker-compose logs."
    exit 1
fi

echo "[INFO] Waiting $DELAY seconds for containers to initialize..."
sleep $DELAY

# Step 2: Start MQTT Bridge in a separate terminal
echo "[INFO] Launching MQTT Bridge in a new terminal..."

if [[ "$OSTYPE" == "linux-gnu"* || "$OSTYPE" == "darwin"* ]]; then
    # Linux or macOS
    if command -v gnome-terminal &>/dev/null; then
        gnome-terminal -- bash -c "$RUN_SCRIPT --config-file $CONFIG_FILE --mapping-rules $RULES_FILE; exec bash"
    else
        echo "[ERROR] gnome-terminal not found. Please update the script for your terminal (xterm, konsole, etc.)."
        exit 1
    fi
elif [[ "$OSTYPE" == "msys"* || "$OSTYPE" == "cygwin"* ]]; then
    # Windows Git Bash → force external PowerShell window
    start powershell -NoExit -Command "bash '$RUN_SCRIPT' --config-file '$CONFIG_FILE' --mapping-rules '$RULES_FILE'; Read-Host 'Press Enter to close...'"
else
    echo "[ERROR] Unsupported OS: $OSTYPE"
    exit 1
fi

if [ $? -eq 0 ]; then
    echo "[SUCCESS] MQTT Bridge started in a separate terminal."
else
    echo "[ERROR] Failed to start MQTT Bridge."
    exit 1
fi

# Step 3: Final message
echo "============================================================"
echo "✅ Pipeline is ready."
echo "👉 Please activate NiFi data flow before connecting to the pipeline, via:"
echo "   http://localhost:9090/nifi"
echo "============================================================"
