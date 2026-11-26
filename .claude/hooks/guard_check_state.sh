#!/bin/sh
# PreToolUse hook (Edit|Write|MultiEdit|NotebookEdit|Bash): while tools/check_state runs, block changes to the files every relink recompiles
# or reads (recon/include/, scripts/delink_retail.py). HANDOFF_MATCHING.md §8 trap. Lock: work/.check_state.lock (PID).
# The decision is in guard_check_state.py (WORK_PACKAGES D2): a call is blocked only when the protected path is the TARGET of a write
# (redirection, sed -i, cp/mv/rm, git checkout/restore, Python open(...,'w')), not when a command or a text merely names it.
# Since 2026-11-26 (the owner's word) also: git stash / checkout / reset anywhere in the recon repo, with or without a path.
# Test: sh work/hook_test.sh (kept as scripts/hook_test.sh) must print "10 of 10".
cd "$CLAUDE_PROJECT_DIR" 2>/dev/null || exit 0
lock=work/.check_state.lock
[ -f "$lock" ] || exit 0
pid=$(cat "$lock" 2>/dev/null)
kill -0 "$pid" 2>/dev/null || { rm -f "$lock"; exit 0; }      # stale lock
msg=$(python3 -I .claude/hooks/guard_check_state.py 2>/dev/null)
[ -n "$msg" ] || exit 0
echo "tools/check_state is running (PID $pid): every relink recompiles recon/include and reads delink_retail.py. Wait for it to finish ($msg)." >&2
exit 2
