#!/bin/sh
set -eu

# Locate crate and crash (same logic as before)
if [ -x "/crate/bin/crate" ]; then
  CRATE_CMD="/crate/bin/crate"
elif [ -x "/usr/local/bin/crate" ]; then
  CRATE_CMD="/usr/local/bin/crate"
elif [ -x "/usr/bin/crate" ]; then
  CRATE_CMD="/usr/bin/crate"
elif command -v crate >/dev/null 2>&1; then
  CRATE_CMD="crate"
else
  echo "ERROR: crate binary not found." >&2
  exit 1
fi

if [ -x "/crate/bin/crash" ]; then
  CRASH_CMD="/crate/bin/crash"
elif [ -x "/usr/local/bin/crash" ]; then
  CRASH_CMD="/usr/local/bin/crash"
elif [ -x "/usr/bin/crash" ]; then
  CRASH_CMD="/usr/bin/crash"
elif command -v crash >/dev/null 2>&1; then
  CRASH_CMD="crash"
else
  CRASH_CMD=""
fi

echo "Starting CrateDB using: $CRATE_CMD $*"
"$CRATE_CMD" "$@" &
CRATE_PID=$!

_term() {
  echo "Stopping container, forwarding signal to CrateDB (pid $CRATE_PID)..."
  kill -TERM "$CRATE_PID" 2>/dev/null || true
  wait "$CRATE_PID" 2>/dev/null || true
  exit 0
}
trap _term TERM INT

echo "Waiting for CrateDB to be available…"
if [ -n "$CRASH_CMD" ]; then
  until "$CRASH_CMD" -c "SELECT 1" >/dev/null 2>&1; do
    sleep 1
  done
else
  # fallback small wait if crash not present
  sleep 5
fi

echo "Applying schema files from /crateDB/schema"
for f in /crateDB/schema/*.sql; do
  if [ ! -e "$f" ]; then
    echo "No schema files found in /crateDB/schema"
    break
  fi

  echo "-> Running $f"
  if [ -n "$CRASH_CMD" ]; then
    # temporarily disable exit-on-error so a bad SQL file won't stop the whole script
    set +e
    cat "$f" | "$CRASH_CMD" 2>&1 | tee "/var/log/crash-$(basename "$f").log"
    RC=$?
    set -e

    if [ $RC -ne 0 ]; then
      echo "Warning: crash returned exit code $RC for $f — continuing. See /var/log/crash-$(basename "$f").log for details."
    fi
  else
    echo "Warning: 'crash' client not found; skipping $f" >&2
  fi
done

echo "Initialization complete."
wait "$CRATE_PID"
