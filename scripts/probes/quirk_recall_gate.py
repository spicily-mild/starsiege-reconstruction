"""Recall gate for the hunk rules of scripts/quirk_triggers_next.py that had no recall test (2026-12-06, toolfin run 192).
usage: SS_WORK=work/t192/quirk_recall .venv/bin/python -I scripts/probes/quirk_recall_gate.py [C-id ...]
A PLANTED REVERSION per rule: the recon file that holds the function is copied into the scratch folder, the winning spelling named by the
docs/BORLAND_QUIRKS.md row is undone by a text substitution (PLANTS below; no copy of a recon source is kept), the copy is compiled, funcdiff
compares the function with retail and the hunk goes to the rule: it must FIRE with its C-id. Also prints the exact (unplanted) file's hit.
One line per C-id: function, substitution, FIRES / does not fire / not constructible / compile error; then the tool's own --gate on NEW;
last line GATE PASSED (>= 5 of 7 fire and --gate ok) or GATE FAILED (n). Nothing is dropped silently: the counts are on the last line before it."""
import sys, os, subprocess, importlib.util
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OLD = ROOT + '/scripts/quirk_triggers.py'
NEW = ROOT + '/scripts/quirk_triggers_next.py'
sys.path.insert(0, ROOT + '/scripts')
os.environ.setdefault('SS_WORK', 'work/t192/quirk_recall')
W = os.path.join(ROOT, os.environ['SS_WORK'])
spec = importlib.util.spec_from_file_location('qt_new', NEW); q = importlib.util.module_from_spec(spec); spec.loader.exec_module(q)
import calibrate as c
FL = c.SETS['base'] if hasattr(c, 'SETS') else c.BASE
# C-id: (recon file, function symbol substring, retail address, [(winning spelling, losing spelling)], description)
PLANTS = {}
def plant(cid, f, sym, addr, subs, why): PLANTS[cid] = (f, sym, addr, subs, why)
