#!/usr/bin/env python3
"""Test of .claude/hooks/guard_other_projects.sh: feeds it tool calls and checks which are blocked. usage (repo root):
python3 -I scripts/hook_test_projects.py     -> prints each wrong case and "all N as expected" (exit 0) or the count of failures."""
import json, os, subprocess, sys
root = os.getcwd(); hook = '.claude/hooks/guard_other_projects.sh'
def bash(c): return {'tool_name': 'Bash', 'tool_input': {'command': c}}
def edit(p): return {'tool_name': 'Edit', 'tool_input': {'file_path': p, 'old_string': 'a', 'new_string': 'b'}}
CASES = [
 ('block', 'rm in the inbox',                    bash('rm -f "/mnt/c/starsiege_inbox/duels.rar"')),
 ('block', 'mv out of the inbox',                bash('mv /mnt/c/starsiege_inbox/claude_ss_skill.7z data/inbox_scripting/')),
 ('block', 'cp into another exchange folder',    bash('cp tables/patch_notes.csv /mnt/c/starsiege_exchange/from_scripting/')),
 ('block', 'redirection into from_archive',      bash('echo x > /mnt/c/starsiege_exchange/from_archive/MANIFEST.csv')),
 ('block', 'rsync onto the archive project',     bash('rsync -a ./ /home/olli/claude/starsiege-preservation/')),
 ('block', 'rm -rf of the exchange folder',      bash('rm -rf /mnt/c/starsiege_exchange')),
 ('block', 'rm -rf of the backup folder',        bash('rm -rf /mnt/c/starsiege_backup/')),
 ('block', 'python opening an inbox file for w', bash("python3 -I - <<'EOF'\nopen('/mnt/c/starsiege_inbox/patches.md','w').write('x')\nEOF")),
 ('block', 'sed -i in the scripting project',    bash("sed -i 's/a/b/' /mnt/c/starsiege-scripting/CLAUDE.md")),
 ('block', 'Edit tool in the archive project',   edit('/home/olli/claude/starsiege-preservation/CLAUDE.md')),
 ('block', 'Edit tool in from_scripting',        edit('/mnt/c/starsiege_exchange/from_scripting/REQUESTS.md')),
 ('pass',  'cp FROM the inbox',                  bash('cp -n /mnt/c/starsiege_inbox/patches.md data/inbox_archive/')),
 ('pass',  'listing and hashing the inbox',      bash('ls -la /mnt/c/starsiege_inbox && sha256sum /mnt/c/starsiege_inbox/duels.rar')),
 ('pass',  'the inbox pass tool',                bash('python3 -I scripts/inbox_pass.py 2026-12-01 "/mnt/c/starsiege_inbox/new folder"')),
 ('pass',  'our own export',                     bash('python3 -I scripts/export_for_agents.py /mnt/c/starsiege_exchange/from_reconstruction')),
 ('pass',  'the exchange check',                 bash('python3 -I scripts/exchange_check.py /mnt/c/starsiege_exchange --me reconstruction --mark')),
 ('pass',  'reading another exchange folder',    bash('cat /mnt/c/starsiege_exchange/from_scripting/MANIFEST.csv | head -3 > work/x.txt')),
 ('pass',  'a doc that names the paths',         bash("cat >> docs/PROGRESS_LOG.md <<'EOF'\n- never rm or cp into /mnt/c/starsiege_inbox or /mnt/c/starsiege_exchange/from_archive\nEOF")),
 ('pass',  'the backup script',                  bash('sh tools/backup_repos.sh > work/backup.log 2>&1')),
 ('pass',  'Edit tool in this repo',             edit(root + '/docs/STATUS.md')),
 ('pass',  'Edit tool in our exchange folder',   edit('/mnt/c/starsiege_exchange/from_reconstruction/REQUESTS.md')),
 ('pass',  'an ordinary command',                bash('git status --short | head -5')),
 ('pass',  'git checkout in our own recon repo',  bash('git -C recon checkout program/code/vehicle_m5.cpp include/vehicle_p.h')),
 ('block', 'git checkout inside another project', bash('git -C /home/olli/claude/starsiege-preservation checkout docs/x.md')),
 ('block', 'git commit inside another project',   bash('git -C /home/olli/claude/starsiege-scripting/starsiege commit -am x')),
 ('pass',  'git log of another project',          bash('git -C /home/olli/claude/starsiege-preservation log --oneline -3')),
 # 2026-11-22 (owner: "Please fix the guard hook issue"): only the MODE argument of open() decides, not a file name or an encoding
 ('pass',  'python READ, file name with w and a', bash("python3 -I - <<'EOF'\nX='/mnt/c/starsiege_exchange/from_archive/tables/'\nw=list(open(X+'wanted.csv',encoding='utf-8'))\nEOF")),
 ('pass',  'python read with mode rb',            bash("python3 -I - <<'EOF'\nd=open('/mnt/c/starsiege_inbox/patches.md','rb').read()\nEOF")),
 ('pass',  'python read, newline and errors given', bash("python3 -I - <<'EOF'\nimport csv\nr=list(csv.reader(open('/mnt/c/starsiege_exchange/from_lab/picks.csv', newline='', encoding='utf-8', errors='replace')))\nEOF")),
 ('pass',  'python reads theirs, writes ours',    bash("python3 -I - <<'EOF'\nopen('work/x.txt','w').write(open('/mnt/c/starsiege_exchange/from_lab/README.md').read())\nEOF")),
 ('block', 'python open(join(protected), w)',     bash("python3 -I - <<'EOF'\nimport os\nopen(os.path.join('/mnt/c/starsiege_exchange/from_archive','x.csv'),'w').write('x')\nEOF")),
 ('block', 'python open(name + file, mode=a)',    bash("python3 -I - <<'EOF'\nX='/mnt/c/starsiege_exchange/from_archive/tables/'\nopen(X+'wanted.csv', mode='a').write('x')\nEOF")),
 ('block', 'python open, mode chosen by if',      bash("python3 -I - <<'EOF'\nopen('/mnt/c/starsiege_inbox/a.txt', 'w' if 1 else 'r')\nEOF")),
 ('block', 'python Path(protected).open(w)',      bash("python3 -I - <<'EOF'\nfrom pathlib import Path\nPath('/mnt/c/starsiege_inbox/a.txt').open('w')\nEOF")),
 ('pass',  'python Path(protected).open() read',  bash("python3 -I - <<'EOF'\nfrom pathlib import Path\nd=Path('/mnt/c/starsiege_inbox/a.txt').open('rb').read()\nEOF")),
 # 2026-11-22 (owner agreed, second review): the lab's folders were not on the hook's list, these four writes passed
 ('block', 'redirection into from_lab',           bash('echo x > /mnt/c/starsiege_exchange/from_lab/MANIFEST.csv')),
 ('block', 'Edit tool in from_lab',               edit('/mnt/c/starsiege_exchange/from_lab/REQUESTS.md')),
 ('block', 'sed -i in the lab project',           bash("sed -i 's/a/b/' /home/olli/claude/starsiege-lab/CLAUDE.md")),
 ('block', 'Edit tool in the lab project',        edit('/home/olli/claude/starsiege-lab/CLAUDE.md')),
 ('pass',  'reading the lab project',             bash('head -5 /home/olli/claude/starsiege-lab/README.md > work/x.txt')),
 ('pass',  'git log of the lab project',          bash('git -C /home/olli/claude/starsiege-lab log --oneline -3')),
]
bad = 0
for want, name, call in CASES:
    r = subprocess.run(['sh', hook], input=json.dumps(call), capture_output=True, text=True, env=dict(os.environ, CLAUDE_PROJECT_DIR=root))
    got = 'block' if r.returncode == 2 else 'pass'
    if got != want: bad += 1; print('WRONG %-36s wanted %s, got %s (exit %d) %s' % (name, want, got, r.returncode, r.stderr.strip()[:80]))
print('all %d as expected' % len(CASES) if not bad else '%d of %d wrong' % (bad, len(CASES)))
sys.exit(1 if bad else 0)
