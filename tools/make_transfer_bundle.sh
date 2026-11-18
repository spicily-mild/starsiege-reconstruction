#!/bin/sh
# Pack everything needed to continue the project on another machine (Windows PC with WSL2: docs/WSL2_SETUP.md).
# usage: sh tools/make_transfer_bundle.sh [OUTDIR=~/starsiege_transfer]
# Writes into OUTDIR:
#   starsiege_project.tar.gz  the repo with .git, recon/ (own git repo), tribes/, data/   (not work/, .venv: regenerated)
#   bc5_tools.tar.gz          ~/.wine-bc5/drive_c/BC5 and TASM (Borland C++ 5.02 + TASM 5.2 as installed here)
#   claude_history.tar.gz     ~/.claude/projects/<this project>/ (conversation history and memory, for /resume)
#   MANIFEST.txt              sha256 sums, git HEADs, and the check_state result the new machine must reproduce
# PRIVATE: the bundle holds Tribes source and Starsiege game files (copyrighted). Move it by USB/LAN only; never put it in a
# cloud-synced folder (OneDrive syncs Desktop and Documents by default) or anywhere public.
set -e
cd "$(dirname "$0")/.."
ROOT=$(pwd); OUT=${1:-$HOME/starsiege_transfer}
[ -f work/.check_state.lock ] && kill -0 "$(cat work/.check_state.lock)" 2>/dev/null && { echo "check_state is running; wait"; exit 1; }
[ -z "$(git status --porcelain)" ] || { echo "repo has uncommitted changes; commit first:"; git status --short | head; exit 1; }
[ -z "$(git -C recon status --porcelain)" ] || { echo "recon/ has uncommitted changes; commit first"; exit 1; }
need=$(( $(du -sk .git recon tribes data | awk '{s+=$1} END {print s}') + $(du -sk "$HOME/.wine-bc5/drive_c/BC5" | cut -f1) ))
free=$(df -k --output=avail "$(dirname "$OUT")" | tail -1)
[ "$free" -gt "$need" ] || { echo "not enough space in $(dirname "$OUT"): need about $((need/1024)) MB (uncompressed bound), have $((free/1024)) MB; give another OUTDIR"; exit 1; }
mkdir -p "$OUT"
NAME=$(basename "$ROOT"); PARENT=$(dirname "$ROOT")
echo "packing project ..."
tar -C "$PARENT" -czf "$OUT/starsiege_project.tar.gz" --exclude="$NAME/work" --exclude="$NAME/.venv" --exclude='__pycache__' "$NAME"
echo "packing Borland tools ..."
tar -C "$HOME/.wine-bc5/drive_c" -czf "$OUT/bc5_tools.tar.gz" BC5 TASM
KEY=$(echo "$ROOT" | sed 's|[^A-Za-z0-9]|-|g')        # Claude Code's folder name: every non-alphanumeric character -> '-'
if [ -d "$HOME/.claude/projects/$KEY" ]; then
  echo "packing Claude history ..."; tar -C "$HOME/.claude/projects" -czf "$OUT/claude_history.tar.gz" -- "$KEY"   # the name starts with '-'  
fi
{
  echo "Starsiege project transfer bundle, made $(date -u +%Y-%m-%dT%H:%MZ) on $(hostname)"
  echo "original path: $ROOT   (recreate the same path on the new machine: docs/WSL2_SETUP.md)"
  echo "repo HEAD:   $(git log --oneline -1)"
  echo "recon HEAD:  $(git -C recon log --oneline -1)"
  echo "tribes HEAD: $(git -C tribes rev-parse HEAD)"
  echo "expected after setup: tools/check_state --full -> ALL CHECKS PASSED, M4+ line with ', 0 of them outside .reloc'"
  echo "last result here: $(grep 'M4+:' work/cs_full.log 2>/dev/null | cut -c1-150)"
  echo; (cd "$OUT" && sha256sum *.tar.gz)
} > "$OUT/MANIFEST.txt"
ls -la "$OUT"; cat "$OUT/MANIFEST.txt"
