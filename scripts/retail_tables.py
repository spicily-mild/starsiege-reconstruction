"""Write retail-address copies of the tables that hold 1.004 addresses: tables/console_commands_retail.csv and
tables/script_callbacks_retail.csv. Functions are mapped with tables/crossbuild_1004_1000.csv; a call site keeps its offset inside
the function and is accepted only if retail has a `call` (0xe8) there. Rows that do not map get an empty retail address.
usage (repo root): python3 -I scripts/retail_tables.py"""
import csv, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
exe = c.load_exe()
pair = {int(r['addr_A'], 16): int(r['addr_B'], 16) for r in csv.DictReader(open(ROOT + '/tables/crossbuild_1004_1000.csv'))}
def is_call(a):
    try: return c.retail_bytes(exe, a, 1)[0] == 0xe8
    except Exception: return False
out = {}
rows = list(csv.DictReader(open(ROOT + '/tables/console_commands.csv')))
ok = 0
with open(ROOT + '/tables/console_commands_retail.csv', 'w', newline='') as f:
    w = csv.writer(f); w.writerow(['register_func', 'call_site', 'id', 'name', 'register_func_1004', 'call_site_1004'])
    for r in rows:
        fa = int(r['register_func'], 16); sa = int(r['call_site'], 16); rf = pair.get(fa)
        rs = rf + (sa - fa) if rf is not None else None
        if rs is not None and not is_call(rs): rs = None
        ok += rs is not None
        w.writerow(['%#x' % rf if rf else '', '%#x' % rs if rs else '', r['id'], r['name'], r['register_func'], r['call_site']])
print('console_commands_retail.csv: %d of %d call sites mapped and checked' % (ok, len(rows)))
rows = list(csv.DictReader(open(ROOT + '/tables/script_callbacks.csv'))); ok = 0
with open(ROOT + '/tables/script_callbacks_retail.csv', 'w', newline='') as f:
    w = csv.writer(f); w.writerow(['addr', 'proposed_name', 'evidence', 'addr_1004'])
    for r in rows:
        ra = pair.get(int(r['addr'], 16)); ok += ra is not None
        w.writerow(['%#x' % ra if ra else '', r['proposed_name'], r['evidence'], r['addr']])
print('script_callbacks_retail.csv: %d of %d functions mapped' % (ok, len(rows)))
