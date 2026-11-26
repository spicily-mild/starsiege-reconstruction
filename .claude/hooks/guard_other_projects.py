"""PreToolUse guard: block a tool call that WRITES into another project's folder, the owner's inbox, or the other projects'
exchange folders (docs/THREE_PROJECTS.md §10). The paths are in other_projects.txt beside this file.
It reuses the write-target analysis of guard_check_state.py (redirections, sed -i, cp/mv/rm/rsync destinations, git writes,
Python that opens for writing) with another path list: reading those folders, copying FROM them and naming them in text pass.
Limits: a path built from a shell variable or inside a called script is not seen; the tools carry their own guards for that.
Reads the PreToolUse JSON on stdin; prints a one-line reason when the call must be blocked. Test: scripts/hook_test_projects.py."""
import os, re, sys
here = os.path.dirname(os.path.abspath(__file__))
paths = [l.strip() for l in open(os.path.join(here, 'other_projects.txt'), encoding='utf-8') if l.strip() and not l.startswith('#')]
inside = [re.escape(p) + r'(?![\w.-])' for p in paths if not p.endswith('=')]                      # the folder and everything in it
exact = [re.escape(p[:-1]) + r'/?(?![\w/.-])' for p in paths if p.endswith('=')]                   # the folder itself only
src = open(os.path.join(here, 'guard_check_state.py'), encoding='utf-8').read()
assert src.rstrip().endswith('main()'), 'guard_check_state.py no longer ends with main()'
ns = {'__name__': 'guard_other_projects'}
exec(compile(src.rstrip()[:-len('main()')], 'guard_check_state.py', 'exec'), ns)                   # the functions, without running it
ns['PROT'] = re.compile('|'.join(inside + exact))
ns['RECON_TREE'] = False                                                                           # 2026-11-26: git stash/checkout/reset in recon is the check_state guard's rule, not this one's
ns['RECON_REL'] = False                                                                            # 2026-11-22: `git -C recon checkout include/x.h` is our own repo
ns['PARENTS'] = {'/mnt/c', '/home/olli', '/home/olli/claude', '~', '/'}
ns['OLD'] = re.compile(r"sed\s+-i|>\s*\S*starsiege|\b(cp|mv|tee|rm|rsync)\b|open\([^)]*[\x27\x22][wa]|\.write\(|git (checkout|restore|clean)")
ns['main']()
