"""Spelling round on ESCSDelegate::gotMasterServer 0x45ff3c (lead, 180th). Base: recon/program/tools_wf_escs/gotMasterServer_99.1.txt
(the `motd;` line makes no code: a match that needs it is rejected). Run from the repo root: python3 -I THIS."""
import subprocess, os, sys
base = open('work/lead/code/esCSDelegate.cpp').read()
NAME = "               if (!name)\n                  name = SimTagDictionary::getString(manager, IDSTR_UNKNOWN);\n"
V = {
 'mgr_local': ((NAME, "               if (!name)\n               {\n                  SimManager *m = manager;\n                  name = SimTagDictionary::getString(m, IDSTR_UNKNOWN);\n               }\n"),),
 'r2_msg_local': ((NAME, "               if (!name)\n               {\n                  SimManager *m = manager;\n                  name = SimTagDictionary::getString(m, IDSTR_UNKNOWN);\n               }\n"), ("      motd;\n", ""), ("void ESCSDelegate::gotMasterServer(const char *address, const char *name, const char *motd, bool firstPacket)\n{\n", "void ESCSDelegate::gotMasterServer(const char *address, const char *name, const char *motd, bool firstPacket)\n{\n   const char *msg = motd;\n")),
 'r2_early_return': ((NAME, "               if (!name)\n               {\n                  SimManager *m = manager;\n                  name = SimTagDictionary::getString(m, IDSTR_UNKNOWN);\n               }\n"), ("   if (firstPacket)\n   {\n      motd;\n", "   if (!firstPacket)\n      return;\n   {\n")),
 'r2_motd_first': ((NAME, "               if (!name)\n               {\n                  SimManager *m = manager;\n                  name = SimTagDictionary::getString(m, IDSTR_UNKNOWN);\n               }\n"), ("      motd;\n      if (SimGame::get()->getManager(SimGame::SERVER) != manager && motd)", "      if (motd && SimGame::get()->getManager(SimGame::SERVER) != manager)")),
 'r2_nested': ((NAME, "               if (!name)\n               {\n                  SimManager *m = manager;\n                  name = SimTagDictionary::getString(m, IDSTR_UNKNOWN);\n               }\n"), ("      motd;\n      if (SimGame::get()->getManager(SimGame::SERVER) != manager && motd)\n      {", "      if (SimGame::get()->getManager(SimGame::SERVER) != manager)\n      if (motd)\n      {")),
}
env = dict(os.environ, SS_WORK='work/lead')
os.makedirs('work/lead/gms/code', exist_ok=True)
for k, v in V.items():
    s = base
    pairs = list(v)
    for o, n in pairs:
        if o is None: continue
        assert o in s, (k, o); s = s.replace(o, n)
    p = 'work/lead/gms/code/esCSDelegate.cpp'; open(p, 'w').write(s)
    r = subprocess.run([sys.executable, '-I', '../scripts/try_func.py', '../' + p, 'gotMasterServer', '0x45ff3c'], cwd='work', env=env, capture_output=True, text=True)
    print(f"{k:16s}", (r.stdout + r.stderr).splitlines()[0])
