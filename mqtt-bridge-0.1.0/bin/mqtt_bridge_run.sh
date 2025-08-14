#!/bin/sh
set -x

# Find my path to use when calling scripts
MYPATH="$(dirname "$0")"

# Configure logging
if [ -z "$MQTT_BRIDGE_LOG4J_OPTS" ]
then
    MQTT_BRIDGE_LOG4J_OPTS="-Dlog4j2.configurationFile=file:${MYPATH}/../config/log4j2.properties"
fi

# Default config and mapping rules (adjust paths as needed)
CONFIG_FILE="${MYPATH}/../config/application.properties"
MAPPING_RULES="${MYPATH}/../config/topic-mapping-rules.json"

exec java $MQTT_BRIDGE_LOG4J_OPTS -classpath "${MYPATH}/../libs/*" io.strimzi.kafka.bridge.mqtt.Main --config-file "$CONFIG_FILE" --mapping-rules "$MAPPING_RULES" "$@"