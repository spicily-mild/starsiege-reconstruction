#!/bin/sh
# Back up the committed history of both repos (this one and the private recon/) as git bundles outside the WSL disk image.
# usage: sh tools/backup_repos.sh [OUTDIR=/mnt/c/starsiege_backup]
# Keeps the last 10 bundles of each repo. Restore: git clone OUTDIR/<name>.bundle <dir>.
# PRIVATE: recon bundles hold Tribes-derived code. OUTDIR must stay on this machine and outside any cloud-synced folder
# (OneDrive syncs Desktop and Documents). /mnt/c is the Windows disk: it survives a broken or reset WSL image, not a disk failure.
set -e
cd "$(dirname "$0")/.."
OUT=${1:-/mnt/c/starsiege_backup}
case "$OUT" in *OneDrive*|*Desktop*|*Documents*) echo "refusing a cloud-synced folder: $OUT"; exit 1;; esac
mkdir -p "$OUT"
STAMP=$(date +%Y%m%d_%H%M)
for repo in . recon; do
  name=$( [ "$repo" = . ] && echo starsiege || echo recon )
  git -C "$repo" bundle create "$OUT/${name}_$STAMP.bundle" --all 2>/dev/null
  git -C "$repo" bundle verify "$OUT/${name}_$STAMP.bundle" >/dev/null 2>&1 || { echo "verify failed: $name"; exit 1; }
  ls -1t "$OUT"/${name}_*.bundle | tail -n +11 | xargs -r rm --
  echo "$name: $(git -C "$repo" log --oneline -1 | cut -c1-60) -> $OUT/${name}_$STAMP.bundle ($(du -k "$OUT/${name}_$STAMP.bundle" | cut -f1) KB)"
done
