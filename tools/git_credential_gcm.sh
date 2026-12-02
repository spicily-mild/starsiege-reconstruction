#!/bin/sh
# Git credential helper for this repo's GitHub remote (`origin`, private; the owner, 2026-12-02: "Its time to put our work on github.com",
# "Check how the lab did it"). The lab's method and text (its scripts/git_credential_gcm.sh, note LN-029), copied so that this repo does
# not depend on the lab's folder: it runs Git for Windows' Git Credential Manager from WSL. The sign-in is a window on the Windows
# desktop, the token is kept by Windows, nothing is stored in this repo. GCM stops with "Failed to locate 'git.exe' executable on the
# path" when started from this WSL, so it is told where git.exe is: GIT_EXEC_PATH is the first place it looks, and WSLENV hands the
# variable to the Windows process. Set here, in the helper's own process, it never reaches the Linux git.
# Use: git config credential.helper "$PWD/tools/git_credential_gcm.sh"   (this repo only; recon/ has no remote and gets none)
GIT_EXEC_PATH='C:\Program Files\Git\ucrt64\libexec\git-core'
WSLENV="GIT_EXEC_PATH${WSLENV:+:$WSLENV}"
export GIT_EXEC_PATH WSLENV
exec "/mnt/c/Program Files/Git/ucrt64/bin/git-credential-manager.exe" "$@"
