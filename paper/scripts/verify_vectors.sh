#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../vectors"
sha256sum -c SHA256SUMS
