#!/bin/sh
# One-time setup on Debian/Ubuntu. Run from the repo root: sh tools/setup_linux.sh
set -e
sudo dpkg --add-architecture i386
sudo apt-get update   # package names below are for Ubuntu/Debian; adjust for other distros
sudo apt-get install -y git python3 python3-pip python3-venv binutils p7zip-full tmux \
     wine wine32:i386 openjdk-21-jdk libreoffice-core unzip
# Python helpers (optional; the core pipeline is stdlib-only)
python3 -m venv .venv && .venv/bin/pip install pefile capstone
# Dedicated Wine prefix for the Borland tools
WINEPREFIX="$HOME/.wine-bc5" wineboot -u
mkdir -p data work ghidra recon
[ -d tribes ] || { git clone https://github.com/AltimorTASDK/TribesRebirth tribes &&
                   git -C tribes checkout 1105fd0890c19c13f816b91e51b9cf0658ffc63c; }
[ -d recon/.git ] || git -C recon init
chmod +x tools/bcwine tools/bcc32 tools/tlink32 tools/tdump
echo "Now copy the Borland install into $HOME/.wine-bc5/drive_c/BC5 and run: tools/bcc32 (no args)"
