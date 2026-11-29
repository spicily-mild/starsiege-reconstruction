#!/usr/bin/env python3
"""Does this machine and this project folder have what the project needs? Standard library only; Windows and Linux.

Usage (in your project folder):  python3 -I kit_check.py --me archive|scripting|reconstruction [--exchange ROOT]
Checks and prints one line each (ok / MISSING / note): the Python version; the programs the project's own instructions name;
whether the exchange folder is reachable and your from_<me> folder is writable; whether the shared tools are there; whether the
two shared skills are installed in ./.claude/skills; whether this folder looks like your project and is not inside another
project; whether ./.claude/settings.json keeps the file tools out of the other projects' folders. It changes nothing.
MISSING programs are for the owner to install (sudo apt install ... in WSL); everything else you can fix yourself.
"""
import sys, os, shutil, json, platform
NEED = {
 'archive': (['git', 'wget', 'curl', 'rsync', '7z', 'unzip', 'unar', 'cabextract', 'catdoc', 'jq', 'isoinfo'], ['innoextract', 'unshield', 'par2'],
             ['docs/HANDOFF.md', 'data/manifest.csv', 'scripts/verify.py', 'scripts/selftest.sh', '.claude/settings.json']),
 'scripting': (['git'], ['7z', 'objdump'], ['docs/NEXT_STEPS.md', 'docs/STARSIEGE_SCRIPTING.md', 'scripts/cs_lint.py', '.claude/settings.json']),
 'reconstruction': (['git', '7z', 'objdump', 'wine'], [], ['docs/STATUS.md', 'tools/check_state', 'scripts/export_for_agents.py']),
}
TOOLS = ['exchange_check.py', 'exchange_manifest.py', 'safe_copy.py', 'contact_scan.py', 'index_verify.py', 'retail_lookup.py', 'kit_check.py']
SKILLS = {'archive': ['starsiege-exchange', 'verified-copy'], 'scripting': ['starsiege-exchange', 'verified-copy'], 'reconstruction': ['inbox-intake', 'verified-copy']}
def main():
    a = sys.argv[1:]
    if '--me' not in a: sys.exit(__doc__)
    me = a[a.index('--me') + 1]
    if me not in NEED: sys.exit('--me must be archive, scripting or reconstruction')
    root = a[a.index('--exchange') + 1] if '--exchange' in a else ('C:\\starsiege_exchange' if os.name == 'nt' else '/mnt/c/starsiege_exchange')
    miss = 0
    def line(ok, what, note=''):
        nonlocal miss
        miss += (ok is False); print('%-8s %s%s' % ('ok' if ok else ('note' if ok is None else 'MISSING'), what, (' : ' + note) if note else ''))
    line(sys.version_info >= (3, 8), 'Python %s on %s' % (platform.python_version(), platform.system()), '' if sys.version_info >= (3, 8) else 'needs 3.8 or newer')
    must, nice, files = NEED[me]
    for p in must: line(bool(shutil.which(p)), 'program ' + p, '' if shutil.which(p) else 'named in your instructions; ask the owner to install it')
    for p in nice: line(True if shutil.which(p) else None, 'program ' + p, '' if shutil.which(p) else 'optional; not installed')
    if me == 'scripting':
        # read the hooks' commands first (scripting's note of 2026-11-25: the old note fired whenever "python" was not on PATH)
        cmds = []
        try:
            for ent in (json.load(open('.claude/settings.json', encoding='utf-8')).get('hooks') or {}).values():
                for m in ent or []:
                    cmds += [h.get('command', '') for h in (m.get('hooks') or []) if isinstance(h, dict)]
        except (OSError, ValueError, AttributeError): pass
        import re
        bare = [c for c in cmds if re.search(r'(^|[\s;&|"\'])python(\s|$)', c)]
        py = shutil.which('python')
        if bare: line(True if py else None, 'command "python" in a hook', '' if py else 'a hook in .claude/settings.json calls "python", which is not on PATH: change it to "python3" (or to this interpreter: %s)' % sys.executable)
        else: line(True, 'hooks in .claude/settings.json', '%d command(s), none calls a bare "python"' % len(cmds))
    for f in files: line(os.path.exists(f), 'project file ' + f, '' if os.path.exists(f) else 'this folder does not look like the %s project: run the check in your project folder' % me)
    here = os.path.realpath('.')
    for other, mark in (('reconstruction', 'tools/check_state'), ('archive', 'scripts/wayback-recover.py'), ('scripting', 'scripts/cs_lint.py')):
        if other != me:
            up = here
            while True:
                if os.path.exists(os.path.join(up, mark)): line(False, 'this folder is inside or is the %s project (%s)' % (other, up), 'each project lives in its own folder'); break
                nxt = os.path.dirname(up)
                if nxt == up: break
                up = nxt
    own = os.path.join(root, 'from_' + me)
    line(os.path.isdir(root), 'exchange folder ' + root)
    if os.path.isdir(own):
        t = os.path.join(own, '.write_test_%d' % os.getpid())
        try: open(t, 'w').close(); os.remove(t); line(True, 'your exchange folder is writable: ' + own)
        except OSError as e: line(False, 'your exchange folder is writable: ' + own, str(e))
    else: line(False, 'your exchange folder ' + own)
    for sub in ('both', me):
        d = os.path.join(root, 'from_reconstruction', sub, 'scripts')
        for t in (TOOLS if sub == 'both' else []): line(os.path.isfile(os.path.join(d, t)), 'shared tool ' + t, '' if os.path.isfile(os.path.join(d, t)) else 'expected in ' + d)
    for s in SKILLS[me]:
        ok = os.path.isfile(os.path.join('.claude', 'skills', s, 'SKILL.md'))
        line(True if ok else None, 'skill ' + s, '' if ok else 'copy the folder %s into ./.claude/skills/' % os.path.join(root, 'from_reconstruction', 'both', 'skills', s))
    try: deny = ' '.join(json.load(open('.claude/settings.json', encoding='utf-8')).get('permissions', {}).get('deny', []))
    except (OSError, ValueError): deny = ''
    want = [x for x in ('starsiege_inbox', 'starsiege_exchange/from_') if x not in deny]
    line(True if not want else None, 'settings keep the file tools out of the inbox and the other exchange folders', '' if not want else 'suggested deny rules are on your instruction page, last section')
    print('RESULT: %s' % ('OK' if not miss else '%d MISSING' % miss))
    return 1 if miss else 0
sys.exit(main())
