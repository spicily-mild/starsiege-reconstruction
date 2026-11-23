"""recdel helper: funcdiff every function of hostDelegate/recruitDelegate by (symbol, retail address); prints one line each.
usage (repo root, SS_WORK=work/recdel): .venv/bin/python -I recon/program/tools_recdel/fd_all.py OBJBASE   (OBJBASE = hostDelegate | recruitDelegate)"""
import subprocess, sys, re
base = sys.argv[1]
T = {
 'hostDelegate': [('HostDelegate@$bctr',0x530fcc),('getVisiblePageTab',0x530ffc),('showPage',0x531058),('focusEdit',0x5310a8),('saveServerSettings',0x531110),
  ('saveTeamAllowance',0x531438),('saveTransport',0x531590),('startServer',0x531650),('loadMissionList',0x5318f4),('resetMissionCycling',0x531998),
  ('buildVehicleButtons',0x5319b0),('buildWeaponButtons',0x531be4),('buildItemButtons',0x531df0),('buildTeamButtons',0x532964),('fillTransportCombo',0x532ae4),
  ('setVehicleFilter',0x532c30),('setWeaponFilter',0x532d54),('setItemFilter',0x532f34),('fillGameTypeCombo',0x533084),('updatePreview',0x533120),
  ('updateControls',0x5331c0),('onMessage',0x5334cc),('onMissionChanged',0x5339d4),('onNewContentControl',0x533bd8),('onAdd',0x533c80),('saveServerPrefs',0x533ccc),
  ('loadSettings',0x533cf8),('validate',0x5344bc),('parseNumber',0x534d44),('isNumber',0x534dc8),('showError',0x534df8),('onDialogPop',0x535138),
  ('loadVehicleChecks',0x53517c),('loadWeaponChecks',0x535204),('loadItemChecks',0x53528c)],
 'recruitDelegate': [('RecruitDelegate@$bctr',0x530b24),('fillCanRecruit',0x530b88),('fillPilotList',0x530c4c),('onAdd',0x530cac),('onNewContentControl',0x530cf8),('onMessage',0x530dc0)],
}
import os
for sym, addr in T[base]:
    r = subprocess.run(['.venv/bin/python','-I','scripts/funcdiff.py','work/recdel/%s.obj'%base, sym, hex(addr), '-s'], capture_output=True, text=True)
    out = r.stdout.strip().splitlines()
    if not out: print('%-24s %x  (no output) %s' % (sym, addr, r.stderr.strip()[:60])); continue
    m = re.search(r'compiled (\d+) B.*retail \w+, (\d+) B.*similarity ([\d.]+)%', out[0])
    ident = 'identical' in (out[1] if len(out) > 1 else '')
    print('%-24s %x %s %s' % (sym, addr, out[0][-70:] if not m else 'cmp %s ret %s sim %s%%' % m.groups(), 'IDENT' if ident else ''))
