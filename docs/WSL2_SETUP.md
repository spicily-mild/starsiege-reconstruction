# Moving the project to a Windows PC (WSL2)

Written 2026-11-18. The project keeps running on Linux, inside WSL2 (Ubuntu under Windows), so every tool, path and result stays as it
is: Borland C++ 5.02, TASM and ILINK32 run under Wine there exactly as on the old machine. A native Windows port is not planned.

## 1. On the old machine: make the bundle

Finish or park running work first: both repos must be committed (`git status` clean in the repo and in `recon/`), and no
`tools/check_state` may be running. Then:

```sh
sh tools/make_transfer_bundle.sh              # default OUTDIR ~/starsiege_transfer; or give a USB mount point
```

It writes `starsiege_project.tar.gz` (repo with history, `recon/`, `tribes/`, `data/`), `bc5_tools.tar.gz` (the Borland install from
the Wine prefix), `claude_history.tar.gz` (this project's Claude Code conversations and memory) and `MANIFEST.txt` (checksums, git HEADs,
the check result to reproduce). `work/` and `.venv` are left out; they are rebuilt.
Optional, copied separately: the CD images `~/claude/STARSIEGE1 - English.zip`, `STARSIEGE2 - English.zip` (1.2 GB).

**Private:** the bundle contains the Tribes source and the game files. Move it by USB stick or local network. Do not put it in OneDrive,
Dropbox or any synced folder (OneDrive syncs Desktop and Documents by default), and never anywhere public.

## 2. On the Windows PC: install WSL2

In an administrator PowerShell:
```
wsl --install -d Ubuntu-24.04
```
Reboot if asked, start "Ubuntu", and create the Linux user **`olli`** (the same name keeps every absolute path, the Claude history folder
and the docs valid). Inside Ubuntu, keep the project on the Linux file system (`/home/olli/...`), **not** under `/mnt/c/...`: the Windows
drives are slow from WSL, are case-insensitive (the Tribes headers rely on case), and Windows tools may convert line endings.

## 3. Unpack and set up (inside Ubuntu)

Copy the bundle into WSL, e.g. from a USB stick on `D:`: `cp /mnt/d/starsiege_transfer/* ~/` (or drag the files into
`\\wsl$\Ubuntu-24.04\home\olli\` in Explorer). Then:

```sh
cd ~ && sha256sum -c <(grep tar.gz MANIFEST.txt)                         # checksums match the old machine
mkdir -p ~/claude/transfer/linux_kit && tar -C ~/claude/transfer/linux_kit -xzf starsiege_project.tar.gz
cd ~/claude/transfer/linux_kit/starsiege
sh tools/setup_linux.sh                    # apt packages incl. wine32, the Wine prefix ~/.wine-bc5, .venv (tribes/ and recon/ exist already)
tar -C ~/.wine-bc5/drive_c -xzf ~/bc5_tools.tar.gz                        # BC5 and TASM back into the prefix
tools/bcc32                                # Borland banner and usage
mkdir -p ~/.claude/projects && tar -C ~/.claude/projects -xzf ~/claude_history.tar.gz
curl -fsSL https://claude.ai/install.sh | bash                            # Claude Code inside WSL
```

Git identity: `git config --global user.name ...` and `user.email ...` as on the old machine (both repos are public and pushed since 2026-12-03: `CLAUDE.md`, the handoff skill's step 7).

## 4. Verify before working

```sh
tools/check_target                         # exe hash, tribes commit, bcc32
tools/check_state --full                   # about 4-5 minutes; must print ALL CHECKS PASSED
```
The `M4+` line must contain `, 0 of them outside .reloc` and the same file count as the `last result here` line in `MANIFEST.txt`.
If Wine prints errors about a missing 32-bit environment, re-run `sudo dpkg --add-architecture i386 && sudo apt-get install wine32:i386`.
Then start Claude Code in the project folder (`claude`); `/resume` lists the conversations from the old machine.

## 5. Notes

- Windows Defender can slow the many small compiler runs; excluding the WSL distribution's folder from real-time scanning helps.
- The old machine's `docs/STATUS.md` describes where work stopped; nothing else needs to change for WSL2.
