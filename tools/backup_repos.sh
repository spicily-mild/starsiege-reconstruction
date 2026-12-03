#!/bin/sh
# Back up the committed history of the repos (this one, the private recon/ and ../borland_kit, the Borland kit split out 2026-12-03) as git bundles outside the WSL disk image.
# usage: sh tools/backup_repos.sh [OUTDIR=/mnt/c/starsiege_backup/reconstruction]
# Keeps the last 10 bundles of each repo. The folder C:\starsiege_backup is shared with the two other projects: this script writes and
# prunes only in its own subfolder and only files named <repo>_YYYYMMDD_HHMM.bundle, so it can never delete another project's backup. Restore: git clone OUTDIR/<name>.bundle <dir>.
# PRIVATE: recon bundles hold Tribes-derived code. OUTDIR must stay on this machine and outside any cloud-synced folder
# (OneDrive syncs Desktop and Documents). /mnt/c is the Windows disk: it survives a broken or reset WSL image, not a disk failure.
set -e
cd "$(dirname "$0")/.."
OUT=${1:-/mnt/c/starsiege_backup/reconstruction}
case "$OUT" in *OneDrive*|*Desktop*|*Documents*) echo "refusing a cloud-synced folder: $OUT"; exit 1;; esac
mkdir -p "$OUT"
STAMP=$(date +%Y%m%d_%H%M)
for repo in . recon ../borland_kit; do
  case "$repo" in .) name=starsiege;; recon) name=recon;; *) name=borland_kit;; esac
  [ -d "$repo/.git" ] || { echo "$name: no repo at $repo, skipped"; continue; }
  # set -e ended the script silently here once (2026-11-23: a bit-flipped loose object); say why and how to repair
  if ! git -C "$repo" bundle create "$OUT/${name}_$STAMP.bundle" --all 2>"$OUT/.${name}_bundle_err"; then
    echo "BACKUP FAILED for $name:"; cat "$OUT/.${name}_bundle_err"; rm -f "$OUT/${name}_$STAMP.bundle"
    echo "run git -C $repo fsck --full; a corrupt object can be taken back from the last good bundle (PROGRESS_LOG 2026-11-23)"; exit 1
  fi
  rm -f "$OUT/.${name}_bundle_err"
  git -C "$repo" bundle verify "$OUT/${name}_$STAMP.bundle" >/dev/null 2>&1 || { echo "verify failed: $name"; exit 1; }
  prev=$(ls -1t "$OUT"/${name}_[0-9]*_[0-9]*.bundle | sed -n 2p)      # the bundle before this one: is it still what was written?
  if [ -n "$prev" ] && [ -f "$prev.sha256" ] && [ "$(sha256sum "$prev" | cut -d' ' -f1)" != "$(cut -d' ' -f1 "$prev.sha256")" ]; then
    echo "WARNING: $prev no longer matches its sha256: the backup folder or this machine corrupts files (docs/THREE_PROJECTS.md section 10)"; fi
  sha256sum "$OUT/${name}_$STAMP.bundle" | cut -d' ' -f1 > "$OUT/${name}_$STAMP.bundle.sha256"
  ls -1t "$OUT"/${name}_[0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9]_[0-9][0-9][0-9][0-9].bundle | tail -n +11 | while IFS= read -r old; do rm -- "$old"; rm -f -- "$old.sha256"; done
  echo "$name: $(git -C "$repo" log --oneline -1 | cut -c1-60) -> $OUT/${name}_$STAMP.bundle ($(du -k "$OUT/${name}_$STAMP.bundle" | cut -f1) KB)"
done
