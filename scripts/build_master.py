#!/usr/bin/env python3
"""Merge all naming evidence into one row per function we can say something about.

usage: python3 -I build_master.py <outdir>
writes outdir/function_names_master.csv:
  addr, list_name, best_name, method, confidence, file_or_class, flags
method (in priority order used for best_name):
  code-analysis    hand-decoded dispatch (code_analysis_names.csv), confidence per row
  verified         list Class__method name checked against Tribes (verified_matches.csv)
  string-anchor    sub_ whose literals match one Tribes function
  ordered-fit      sub_ named by source order between two same-file anchors
  vtable-override  sub_ in class C's vtable overriding an ancestor slot with a known name
  vtable-sibling   sub_ overriding a slot whose other overriders agree on one method name
  vtable-slot      sub_ in class C's vtable, method unknown: C::vfunc_<slot> or C::<Anc>_vfunc_<slot>
  file-only        sub_ attributed to a Tribes source file, name unknown
  file-boundary    sub_ between two different files (low)
  unverified-name  list name with no Tribes counterpart (Starsiege-only or renamed)
  registration     handler named from its console-command registration (TedPlugin member pointers)
  script-callback  function that fires a named script callback (descriptive name, conf 60)
Confidence is 0-100 and calibrated by the backtests in layout_backtest.txt and
vtable_backtest.txt. Every non-'verified' name is a GUESS.
"""
import sys, os, csv, collections
od = sys.argv[1]
R = lambda f: list(csv.DictReader(open(os.path.join(od, f), encoding='latin-1')))
L = {int(r['start'], 16): r['name'] for r in R('function_list.csv')}
best = {}
def put(a, name, method, conf, where, flags=''):
    if a not in best or best[a][2] < conf:
        best[a] = (name, method, conf, where, flags)
for r in R('verified_matches.csv'):
    a = int(r['addr'], 16)
    if r['status'] == 'name_match':
        put(a, r['source_name'], 'verified', int(r['confidence']), r['source_loc'], r['changed_flags'])
    else:
        put(a, r['list_name'], 'unverified-name', 30, '', 'no Tribes function of this name')
for r in R('sub_name_proposals.csv'):
    a = int(r['addr'], 16); c = int(r['confidence'])
    if r['method'] in ('string-anchor', 'ordered-fit'):
        put(a, r['proposed_name'], r['method'], c, f"{r['source_file']}:{r['source_line']}")
    else:
        put(a, '', r['method'], c if r['method'] == 'file-only' else 25, r['source_file'],
            'candidates: ' + r['candidates'] if r['candidates'] else '')
# TedPlugin commands registered with a member-function pointer: handler address is direct
tp = os.path.join(od, 'ted_commands.csv')
if os.path.exists(tp):
    for r in R('ted_commands.csv'):
        if r['handler']:
            put(int(r['handler'], 16), f"TedPlugin::{r['name']}", 'registration', 90,
                'TedPlugin', f"console command '{r['name']}' handler (member pointer at registration)")
dp = os.path.join(od, 'definition_ctors.csv')
if os.path.exists(dp):
    for r in R('definition_ctors.csv'):
        put(int(r['addr'], 16), r['name'], 'registration', 90, r['name'].split('::')[0],
            f"constructor called by DatPlugin {r['used_by_commands']}; {r['evidence']}")
cp = os.path.join(od, 'script_callbacks.csv')
if os.path.exists(cp):
    for r in R('script_callbacks.csv'):
        put(int(r['addr'], 16), r['proposed_name'], 'script-callback', 60, '', r['evidence'])
xp = os.path.join(od, 'code_analysis_names.csv')
if os.path.exists(xp):
    for r in R('code_analysis_names.csv'):
        put(int(r['addr'], 16), r['name'], 'code-analysis', int(r['confidence']), r['class'], r['evidence'])
vt_seen = set(); list_err = []
for r in R('vtable_slot_names.csv'):
    if r['kind'] == 'inherited': continue
    a = int(r['func'], 16); ln = L.get(a, '')
    if (a, r['class']) in vt_seen: continue
    vt_seen.add((a, r['class']))
    if ln.startswith(('sub_', 'nullsub')) or ln == '':
        if r['kind'] == 'override':
            put(a, r['proposed_name'], 'vtable-override', 80, r['class'], f"slot {r['slot']} named via {r['named_from_ancestor']}")
        elif r['kind'] == 'override-sibling':
            put(a, r['proposed_name'], 'vtable-sibling', 75, r['class'], f"slot {r['slot']} named by agreeing sibling overrides of {r['named_from_ancestor']}")
        else:
            put(a, r['proposed_name'], 'vtable-slot', 70, r['class'], f"slot {r['slot']}; method name unknown")
for line in open(os.path.join(od, 'vtable_backtest.txt')):
    if line.startswith('  ') and 'list=' in line:
        cls_slot, rest = line.strip().split(': ', 1)
        lst = rest.split(' ')[0][5:]; der = rest.split('derived=')[1]
        for a, n in L.items():
            if n == lst and a in best:
                nm, m, c, w, f = best[a]
                best[a] = (nm, m, c, w, (f + '; ' if f else '') + f'vtable slot suggests {der} ({cls_slot}); list name may be wrong')
with open(os.path.join(od, 'function_names_master.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['addr', 'list_name', 'best_name', 'method', 'confidence', 'file_or_class', 'flags'])
    for a in sorted(best):
        n, m, c, wh, f = best[a]
        w.writerow([f'{a:#x}', L.get(a, ''), n, m, c, wh, f])
cnt = collections.Counter(v[1] for v in best.values())
subs = sum(1 for a, n in L.items() if n.startswith('sub_'))
named_subs = sum(1 for a, v in best.items() if L.get(a, '').startswith('sub_') and v[0])
print(cnt); print(f'sub_ functions: {subs}; given a proposed name: {named_subs}; '
                  f'any attribution: {sum(1 for a in best if L.get(a, "").startswith("sub_"))}')
