#!/bin/sh
# PreToolUse hook (Edit|Write|MultiEdit|NotebookEdit|Bash): while tools/check_state runs, block changes to the files every relink recompiles
# or reads (recon/include/, scripts/delink_retail.py). HANDOFF_MATCHING.md §8 trap. Lock: work/.check_state.lock (PID).
# Bash commands are blocked when they name a protected path and look like a write (sed -i, redirection, cp/mv/tee, python open(...,'w')):
# a python heredoc edit slipped past the Edit-only version on 2026-11-18.
cd "$CLAUDE_PROJECT_DIR" 2>/dev/null || exit 0
lock=work/.check_state.lock
[ -f "$lock" ] || exit 0
pid=$(cat "$lock" 2>/dev/null)
kill -0 "$pid" 2>/dev/null || { rm -f "$lock"; exit 0; }      # stale lock
msg=$(python3 -I -c '
import json, re, sys
d = json.load(sys.stdin); t = d.get("tool_input", {}) or {}
prot = re.compile(r"recon/include/|scripts/delink_retail\.py")
if d.get("tool_name") == "Bash":
    c = t.get("command", "")
    if prot.search(c) and re.search(r"sed\s+-i|>\s*\S*(recon/include|delink_retail)|\b(cp|mv|tee|rm)\b|open\([^)]*[\x27\x22][wa]|\.write\(|git (checkout|restore)", c):
        print("Bash command that writes to recon/include or delink_retail.py")
else:
    p = t.get("file_path") or t.get("notebook_path") or ""
    if prot.search(p): print(p)
')
[ -n "$msg" ] || exit 0
echo "tools/check_state is running (PID $pid): every relink recompiles recon/include and reads delink_retail.py. Wait for it to finish ($msg)." >&2
exit 2
