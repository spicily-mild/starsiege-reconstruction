#!/bin/sh
# PreToolUse hook (Edit|Write|MultiEdit|NotebookEdit|Bash): never write into another project's folder, the owner's inbox or the
# other projects' exchange folders (docs/THREE_PROJECTS.md §10). Decision: guard_other_projects.py; paths: other_projects.txt.
# Test: python3 -I scripts/hook_test_projects.py must print "all N as expected".
cd "$CLAUDE_PROJECT_DIR" 2>/dev/null || exit 0
msg=$(python3 -I .claude/hooks/guard_other_projects.py 2>/dev/null)
[ -n "$msg" ] || exit 0
echo "Blocked: this would write into a folder that belongs to another project or to the owner ($msg). This project writes only inside its repo and /mnt/c/starsiege_exchange/from_reconstruction. Paths: .claude/hooks/other_projects.txt." >&2
exit 2
