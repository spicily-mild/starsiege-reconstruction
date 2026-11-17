#!/bin/sh
# PreToolUse hook (Edit|Write|MultiEdit|NotebookEdit): while tools/check_state runs, block edits to the files every relink recompiles
# or reads (recon/include/, scripts/delink_retail.py). HANDOFF_MATCHING.md §8 trap. Lock: work/.check_state.lock (PID).
cd "$CLAUDE_PROJECT_DIR" 2>/dev/null || exit 0
lock=work/.check_state.lock
[ -f "$lock" ] || exit 0
pid=$(cat "$lock" 2>/dev/null)
kill -0 "$pid" 2>/dev/null || { rm -f "$lock"; exit 0; }      # stale lock
path=$(python3 -I -c 'import json,sys; d=json.load(sys.stdin).get("tool_input",{}); print(d.get("file_path") or d.get("notebook_path") or "")')
case "$path" in
  */recon/include/*|recon/include/*|*/scripts/delink_retail.py|scripts/delink_retail.py)
    echo "tools/check_state is running (PID $pid): every relink recompiles recon/include and reads delink_retail.py. Wait for it to finish, then edit $path." >&2
    exit 2;;
esac
exit 0
