#!/bin/sh
# Test of .claude/hooks/guard_check_state.sh (WORK_PACKAGES D2). usage: sh scripts/hook_test.sh [HOOK]   (repo root)
# Holds work/.check_state.lock with this shell's PID, feeds the hook JSON tool calls, and prints "N of 10" for the gate set
# (5 that must be blocked, 5 that must pass), a second line for the extended set and a third for the recon tree set
# (git stash/checkout/reset in recon, 2026-11-26) and a fourth for Python code that names a header relative to recon/ (2026-11-30).
# Refuses to run while check_state runs.
cd "$(dirname "$0")/.." || exit 1
HOOK=${1:-.claude/hooks/guard_check_state.sh}
lock=work/.check_state.lock
if [ -f "$lock" ] && kill -0 "$(cat "$lock")" 2>/dev/null; then echo "tools/check_state is running: try later"; exit 1; fi
echo $$ > "$lock"; trap 'rm -f "$lock"' EXIT
CLAUDE_PROJECT_DIR=$(pwd) HOOK="$HOOK" python3 -I - <<'EOF_CASES'
import json, os, subprocess
hook = os.environ['HOOK']
def bash(c): return {'tool_name': 'Bash', 'tool_input': {'command': c}}
def bash_in(c, cwd): return {'tool_name': 'Bash', 'cwd': cwd, 'tool_input': {'command': c}}   # cwd = the session's shell folder (PreToolUse JSON)
def edit(p): return {'tool_name': 'Edit', 'tool_input': {'file_path': p, 'old_string': 'a', 'new_string': 'b'}}
root = os.getcwd()
GATE = [
 ('block', 'sed -i on a private header',          bash("sed -i 's/int a/int b/' recon/include/persist.h")),
 ('block', 'redirection into the delinker',       bash("echo '# note' >> scripts/delink_retail.py")),
 ('block', 'python heredoc, path in a variable',  bash("python3 -I - <<'EOF'\np='recon/include/ts_material.h'; s=open(p).read()\nopen(p,'w').write(s.replace('a','b'))\nEOF")),
 ('block', 'git checkout of the delinker',        bash("git checkout scripts/delink_retail.py")),
 ('block', 'Edit tool on a private header',       edit(root + '/recon/include/simGuiCtrl.h')),
 ('pass',  'heredoc into docs/ naming the paths', bash("cat >> docs/PROGRESS_LOG.md <<'EOF'\n- never cp or rm anything in recon/include/ while a relink runs; scripts/delink_retail.py > is read by it\nEOF")),
 ('pass',  'grep of the delinker piped to tee',   bash("grep -n 'prep-only' scripts/delink_retail.py | tee work/grep.txt")),
 ('pass',  'cp FROM the include tree',            bash("cp recon/include/persist.h /tmp/scratch/ && rm -f /tmp/scratch/old.h")),
 ('pass',  'python heredoc writing a doc',        bash("python3 -I - <<'EOF'\np='docs/STATUS.md'; s=open(p).read()\ns+='see recon/include/ and scripts/delink_retail.py (cp, rm, sed -i are blocked)'\nopen(p,'w').write(s)\nEOF")),
 ('pass',  'running the delinker, log elsewhere', bash(".venv/bin/python -I scripts/delink_retail.py --swaps work/x.swaps --prep-only > work/prep.log 2>&1; rm -f work/tmp.txt")),
]
EXT = [
 ('block', 'cp into the include tree',            bash("cp /tmp/new.h recon/include/persist.h")),
 ('block', 'tee into the delinker',               bash("cat x.py | tee scripts/delink_retail.py >/dev/null")),
 ('block', 'rm of a private header',              bash("rm -f recon/include/persist.h")),
 ('block', 'rm -rf of the parent folder',         bash("rm -rf recon")),
 ('block', 'mv of a private header',              bash("mv recon/include/a.h recon/include/b.h")),
 ('block', 'git -C recon restore include/x',      bash("git -C recon restore include/persist.h")),
 ('block', 'cd recon; redirect into include/',    bash("cd recon && echo x > include/new.h")),
 ('block', 'python -c open(...,"a")',             bash("python3 -I -c \"open('scripts/delink_retail.py','a').write('x')\"")),
 ('block', 'python Path.write_text',              bash("python3 - <<'EOF'\nfrom pathlib import Path\nPath('recon/include/x.h').write_text('x')\nEOF")),
 ('block', 'python os.remove',                    bash("python3 - <<'EOF'\nimport os\nos.remove('recon/include/x.h')\nEOF")),
 ('block', 'Write tool on the delinker',          {'tool_name': 'Write', 'tool_input': {'file_path': root + '/scripts/delink_retail.py', 'content': 'x'}}),
 ('block', 'sh -c with a redirect',               bash("sh -c 'echo x > recon/include/y.h'")),
 ('block', 'second line of a multi-line command', bash("echo start\nrm recon/include/a.h\necho done")),
 ('block', 'rm after a line continuation',       bash("ls work && \\\n  rm -f recon/include/a.h")),
 ('pass',  'multi-line commit message',          bash("git commit -q -m \"hook test\n\ncp/rm/sed -i on recon/include/ and scripts/delink_retail.py are blocked\"")),
 ('pass',  'quoted text with a redirect sign',   bash("echo 'use > scripts/delink_retail.py never' >> docs/notes.md")),
 ('pass',  'cat of a private header',             bash("cat recon/include/persist.h | head -20")),
 ('pass',  'git diff / log of the delinker',      bash("git log --oneline -3 -- scripts/delink_retail.py; git diff scripts/delink_retail.py | head")),
 ('pass',  'python reading the delinker',         bash("python3 -I - <<'EOF'\ns=open('scripts/delink_retail.py').read(); open('work/copy.txt','w').write(s[:100])\nEOF")),
 ('pass',  'Edit tool on a doc',                  edit(root + '/docs/STATUS.md')),
 ('pass',  'Edit tool on a recon source file',    edit(root + '/recon/simgui/code/simGuiEditCtrl.cpp')),
 ('pass',  'commit message naming the paths',     bash("git commit -q -m 'hook: block cp/rm/sed -i on recon/include/ and scripts/delink_retail.py only'")),
 ('pass',  'sed -i on another file',              bash("sed -i 's/169/179/' docs/WORK_PACKAGES.md  # recon/include/ untouched")),
 ('pass',  'cp of the delinker to a backup',      bash("cp scripts/delink_retail.py work/delink_retail.py.bak")),
]
# 2026-11-26 (owner: "block git stash, checkout and reset in recon/ while the lock file exists"): the first case is the call that got through that day
TREE = [
 ('block', 'git -C recon stash',                  bash("cd work/chatsch_hdr && git -C ../../recon stash -q && ls")),
 ('block', 'git -C recon stash pop',              bash("git -C recon stash pop -q")),
 ('block', 'cd recon; git checkout of a source',  bash("cd recon && git checkout program/code/vehicle_m1.cpp")),
 ('block', 'git -C recon reset --hard',           bash("git -C recon reset --hard HEAD")),
 ('block', 'git -C recon/program checkout .',     bash("git -C recon/program checkout .")),
 ('block', 'git stash, shell folder is recon',    bash_in("git stash", root + '/recon')),
 ('block', 'git checkout, shell in recon/program', bash_in("git checkout code/x.cpp", root + '/recon/program')),
 ('block', 'sh -c with git -C recon stash',       bash("sh -c 'git -C recon stash'")),
 ('block', 'sed -i include/, shell folder recon', bash_in("sed -i 's/a/b/' include/persist.h", root + '/recon')),
 ('pass',  'git -C recon stash list',             bash("git -C recon stash list")),
 ('pass',  'git stash in the main repo',          bash("git stash")),
 ('pass',  'main-repo checkout from recon',       bash_in("git -C .. checkout docs/STATUS.md", root + '/recon')),
 ('pass',  'recon status, log, diff',             bash("git -C recon status --short; git -C recon log -1 --oneline; git -C recon diff --stat")),
 ('pass',  'git show HEAD:file into work/',       bash("git -C recon show HEAD:program/code/vehicle_m1.cpp > work/old_vehicle_m1.cpp")),
 ('pass',  'recon add and commit',                bash("git -C recon add -A include program/code && git -C recon commit -q -m 'x'")),
 ('pass',  'commit message naming the commands',  bash("git -C recon commit -q -m 'never git stash, git checkout or git reset in recon while the gate runs'")),
 ('pass',  'echo of the command into a doc',      bash("echo 'git -C recon stash is blocked' >> docs/notes.md")),
 ('pass',  'git status, shell folder is recon',   bash_in("git status --short && git log -1 --oneline", root + '/recon')),
]
# 2026-11-30 (review of the 126th session; the owner's word for the change): Python code that writes a header by its path RELATIVE to
# recon/ (`include/x.h`), with the shell folder inside recon/ or after `cd recon`, passed while an agent's check ran (23:15:22 and
# 23:18:23). The first two cases are those two commands in their path handling (the texts they replaced are left out).
PYREL = [
 ('block', 'the 23:15:22 command: list, sorted, loop', bash_in("python3 -I - <<'EOF'\nimport re,glob\nfiles=['include/simCameraOrbit.h','include/simCameraSpline_p.h','program/code/herc_p1.cpp']+[f for f in glob.glob('program/code/*.cpp') if 'worldFarPlane' in open(f).read()]\nfiles=sorted(set(files))\nfor f in files:\n    s=open(f).read()\n    s=re.sub(r'a','b',s)\n    open(f,'w').write(s); print(f)\nEOF\ngrep -rn worldFarPlane program/code | head", root + '/recon')),
 ('block', 'the 23:18:23 command: loop over tuples',   bash_in("python3 -I - <<'EOF'\nimport re\nfor h,old in [('include/tank_p.h','   float  x();\\n'),('include/herc_p.h','   float  x();\\n')]:\n    s=open(h).read()\n    assert s.count(old)==1,h\n    s=s.replace(old,'')\n    open(h,'w').write(s)\nEOF\ngrep -n -A3 'class Vehicle' include/herc_p.h | head", root + '/recon')),
 ('block', 'literal include/ path, shell in recon/',   bash_in("python3 -I - <<'EOF'\nopen('include/tank_p.h','w').write('x')\nEOF", root + '/recon')),
 ('block', 'literal include/ path after cd recon',     bash("cd recon && python3 -I - <<'EOF'\nopen('include/tank_p.h','w').write('x')\nEOF")),
 ('block', 'python -c, shell in recon/',               bash_in("python3 -I -c \"open('include/tank_p.h','a').write('x')\"", root + '/recon')),
 ('block', 'full path: list variable, then a loop',    bash("python3 -I - <<'EOF'\nfiles=['recon/include/a.h','recon/include/b.h']\nfor f in files:\n    open(f,'w').write('x')\nEOF")),
 ('pass',  'reads a header, writes docs (in recon/)',  bash_in("python3 -I - <<'EOF'\ns=open('include/tank_p.h').read()\nopen('../docs/x.md','w').write(s)\nEOF", root + '/recon')),
 ('pass',  'loop reads headers, writes work/',         bash_in("python3 -I - <<'EOF'\nimport glob\nfor f in glob.glob('include/*.h'):\n    n=len(open(f).read())\n    open('../work/sizes.txt','a').write('%s %d\\n' % (f, n))\nEOF", root + '/recon')),
 ('pass',  'writes a recon .cpp (in recon/)',          bash_in("python3 -I - <<'EOF'\nfor f in ['program/code/tank_p1.cpp']:\n    open(f,'w').write(open(f).read())\nEOF", root + '/recon')),
 ('pass',  'include/ from the project folder',         bash("python3 -I - <<'EOF'\nopen('work/include/x.h','w').write('x')\nEOF")),
]
def run(cases, label):
    ok = 0
    for want, name, js in cases:
        p = subprocess.run([hook], input=json.dumps(js), capture_output=True, text=True)
        got = 'block' if p.returncode == 2 else 'pass' if p.returncode == 0 else 'error %d' % p.returncode
        ok += got == want
        print('  %-5s %-5s %s %s' % ('ok' if got == want else 'WRONG', got, name, '' if got == want else '(wanted %s) %s' % (want, p.stderr.strip()[-80:])))
    print('%s: %d of %d' % (label, ok, len(cases)))
run(GATE, 'gate set')
run(EXT, 'extended set')
run(TREE, 'recon tree set (2026-11-26)')
run(PYREL, 'python relative to recon set (2026-11-30)')
EOF_CASES
