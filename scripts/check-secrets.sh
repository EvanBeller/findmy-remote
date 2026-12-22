#!/usr/bin/env bash
set -euo pipefail

repo_dir="${1:-.}"

patterns='BEGIN [A-Z ]*PRIVATE KEY|api/webhook/[A-Za-z0-9_-]{12,}|(password|wifi_pass|token|api[_-]?key)[[:space:]]*[:=][[:space:]]*["'"'][^"'"']+["'"']|https?://[0-9]{1,3}(\.[0-9]{1,3}){3}'

if rg -n -i --hidden \
  --glob '!.git/**' \
  --glob '!scripts/check-secrets.sh' \
  "$patterns" "$repo_dir"; then
  echo "Potential secret or private endpoint detected. Review before publishing." >&2
  exit 1
fi

echo "No matching high-risk secret patterns found."
