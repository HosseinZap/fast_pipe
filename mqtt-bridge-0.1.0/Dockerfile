FROM eclipse-temurin:17-jre

# Install tini
RUN apt-get update && apt-get install -y --no-install-recommends tini \
    && rm -rf /var/lib/apt/lists/*

ENV STRIMZI_HOME=/mqtt-bridge-0.1.0

WORKDIR $STRIMZI_HOME

COPY . .

# Make all shell scripts executable if folders exist
RUN if [ -d bin ]; then find bin -type f -name "*.sh" -exec chmod +x {} \; ; fi \
    && if [ -d docker ]; then find docker -type f -name "*.sh" -exec chmod +x {} \; ; fi

ENTRYPOINT ["bin/docker/mqtt_bridge_run.sh"]