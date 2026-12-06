#!/usr/bin/env bash
# Extract exact MAYO-C commits from the embedded Git repository in the original ZIP.
set -euo pipefail
cd "$(dirname "$0")"
archive=$(realpath "$1")
mkdir -p sources
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
unzip -q "$archive" 'MayoImplement/third_party/MAYO-C/.git/*' -d "$tmp"
repo="$tmp/MayoImplement/third_party/MAYO-C"
while read -r rev commit; do
  mkdir -p "sources/$rev"
  git -C "$repo" archive "$commit" | tar -x -C "sources/$rev"
done < results/revisions.txt
