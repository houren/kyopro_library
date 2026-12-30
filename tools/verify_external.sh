#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p .competitive-verifier
resolved=.competitive-verifier/resolved.json
result=.competitive-verifier/result.json
competitive-verifier oj-resolve --config verify/config.toml --include library verify/yosupo > "$resolved"
if [ -f "$result" ]; then
    set -- --prev-result "$result" "$@"
fi
competitive-verifier verify --verify-json "$resolved" --check-error --change-detection hash \
    --output "$result" "$@"
