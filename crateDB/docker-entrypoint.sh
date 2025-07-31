#!/bin/sh
set -e

# Start CrateDB in the background
crate &

# Wait until CrateDB is ready to accept connections
echo "Waiting for CrateDB to be available…"
until crash -c "SELECT 1" >/dev/null 2>&1; do
  sleep 1
done

echo "Applying schema files from /db/schema"
for f in /db/schema/*.sql; do
  echo "-> Running $f"
  crash -c "\i $f"
done

echo "Initialization complete."

# Bring Crate back to foreground to keep container alive
wait
