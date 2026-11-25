"""Names export: every retail 1.000 function and RTTI class with its name, where the name comes from, and its match state, as one
self-contained HTML page (search, filters) plus the same rows as CSV. For people outside the project (owner, 2026-11-25: "export what
you have already for others to see ... the function names, class names, kind of like the ida html file export ... with a count").
Owner's answers the same day: a local file (not a hosted page), the Tribes-derived names included and marked, a copy to the archive
through the exchange. No code, no recon comments, no file names of recon/: names, addresses, sizes, states only.

usage: python3 -I scripts/names_export.py [OUTDIR=docs/names_export]
  -> OUTDIR/starsiege_1000_names.html, tables/names_export_retail.csv, tables/names_export_classes_retail.csv
Reads tables/function_names_retail.csv (names, method, confidence), tables/match_status.csv (state), tables/rtti_classes_retail.csv.
Gate (tools rule): the counts it prints are checked against status_update.py's figures (functions matching/functional/lib/unstarted)
and the named count against a direct count of function_names_retail.csv; 2026-11-25: equal (8441/68/701/5679; 14889 functions)."""
import csv, collections, html, json, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T = lambda n: os.path.join(ROOT, 'tables', n)
PLACEHOLDER = re.compile(r'(^|::)(sub_|FUN_|fun_|unk_?|thunk_)[0-9a-fA-F]{5,}|^[0-9a-fA-Fx]+$')

# provenance groups (the method column of function_names_retail.csv)
GROUPS = [
    ('tribes', 'Tribes', 'compiled from the Tribes (Darkstar engine) source to the same bytes as retail: the name of the shared engine code'),
    ('carried', '1.004 analysis', 'named in the earlier 1.004 analysis (verified there), carried to 1.000 by matching the function; confidence = how sure the pairing is'),
    ('vtable', 'vtable', 'the class is certain (its vtable in the exe); the method name comes from the same slot in a related class'),
    ('recon', 'reconstruction', 'the name in the reconstruction\'s own C++ (the function may or may not be rebuilt yet, see its state); member names of Starsiege-only classes are often guesses, confidence 0-100'),
    ('guess', 'guess', 'inferred from strings, call order or what the code does; confidence 0-100'),
    ('none', 'none', 'no name yet (the address only)'),
]
def group(method, name):
    if not name or PLACEHOLDER.search(name): return 'none'
    if method.startswith('tribes:'): return 'tribes'
    if method == 'carried:verified': return 'carried'
    if method.startswith('carried:vtable'): return 'vtable'
    if method.startswith(('recon:exact', 'recon:relink', 'recon:functional')): return 'recon'
    return 'guess'

STATES = [('matching', 'rebuilt byte for byte'), ('functional', 'rebuilt, same behaviour, bytes differ'),
          ('lib', 'Borland runtime library (linked from the original .lib)'), ('unstarted', 'not rebuilt yet')]

def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'docs', 'names_export')
    names = {r['addr']: r for r in csv.DictReader(open(T('function_names_retail.csv'), newline=''))}
    status = {r['addr']: r for r in csv.DictReader(open(T('match_status.csv'), newline=''))}
    rows = []
    for a, st in status.items():
        n = names.get(a, {})
        nm = n.get('best_name', '') or ''
        g = group(n.get('method', '') or '', nm)
        rows.append({'addr': a, 'size': int(st['size'] or 0), 'name': nm if g != 'none' else '', 'source': g,
                     'confidence': n.get('confidence', '') if g not in ('none',) else '', 'state': st['status']})
    rows.sort(key=lambda r: int(r['addr'], 16))
    classes = list(csv.DictReader(open(T('rtti_classes_retail.csv'), newline='')))
    per = collections.defaultdict(lambda: collections.Counter())
    for r in rows:
        if '::' in r['name']:
            c = r['name'].rsplit('::', 1)[0]
            per[c]['funcs'] += 1; per[c][r['state']] += 1; per[c]['bytes'] += r['size']
            if r['state'] == 'matching': per[c]['mbytes'] += r['size']
    crow = []
    for c in classes:
        p = per.get(c['name'], {})
        crow.append({'name': c['name'], 'size': int(c['size'] or 0), 'bases': c['bases'].replace('@0', ''), 'funcs': p.get('funcs', 0),
                     'matching': p.get('matching', 0), 'bytes': p.get('bytes', 0), 'mbytes': p.get('mbytes', 0)})
    # counts
    n = len(rows); sc = collections.Counter(r['state'] for r in rows); gc = collections.Counter(r['source'] for r in rows)
    named = n - gc['none']; game = [r for r in rows if r['state'] != 'lib']
    gbytes = sum(r['size'] for r in game); mbytes = sum(r['size'] for r in game if r['state'] == 'matching')
    cl_with = sum(1 for c in crow if c['funcs'])
    figures = {'functions': n, 'named': named, 'states': dict(sc), 'sources': dict(gc), 'game_bytes': gbytes, 'matching_bytes': mbytes,
               'classes': len(crow), 'classes_with_named_functions': cl_with}
    print('functions %d, named %d (%.1f%%); states %s; sources %s' % (n, named, 100.0 * named / n, dict(sc), dict(gc)))
    print('function bytes outside the libraries %d, matching %d (%.1f%%); classes %d, %d with named functions' %
          (gbytes, mbytes, 100.0 * mbytes / gbytes, len(crow), cl_with))
    with open(T('names_export_retail.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, ['addr', 'size', 'name', 'source', 'confidence', 'state'], lineterminator='\n'); w.writeheader(); w.writerows(rows)
    with open(T('names_export_classes_retail.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, ['name', 'size', 'bases', 'funcs', 'matching', 'bytes', 'mbytes'], lineterminator='\n'); w.writeheader(); w.writerows(crow)
    os.makedirs(out, exist_ok=True)
    page = PAGE.replace('/*DATA*/', json.dumps({'f': [[r['addr'], r['size'], r['name'], r['source'], r['confidence'], r['state']] for r in rows],
                                                 'c': [[c['name'], c['size'], c['bases'], c['funcs'], c['matching'], c['bytes'], c['mbytes']] for c in crow],
                                                 'fig': figures, 'groups': GROUPS, 'states': STATES}, separators=(',', ':')).replace('</', '<\\/'))
    p = os.path.join(out, 'starsiege_1000_names.html')
    open(p, 'w', encoding='utf-8').write(page)
    print('wrote %s (%d B), tables/names_export_retail.csv, tables/names_export_classes_retail.csv' % (os.path.relpath(p, ROOT), len(page)))

PAGE = r'''<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Starsiege 1.000 Names</title>
<style>
:root{--bg:#fbfaf7;--fg:#1d1d1b;--mut:#6b6a64;--line:#e2dfd6;--card:#fff;--acc:#2f5d8a;--ok:#2e7d4f;--fn:#8a6d1f;--lib:#6b6a64;--un:#b5b2a8}
@media (prefers-color-scheme:dark){:root{--bg:#161614;--fg:#e8e6df;--mut:#a09e96;--line:#34332f;--card:#1f1f1c;--acc:#7fb0de;--ok:#6cc08f;--fn:#d8b45a;--lib:#a09e96;--un:#55534d}}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--fg);font:14px/1.45 system-ui,-apple-system,"Segoe UI",sans-serif}
main{max-width:1100px;margin:0 auto;padding:24px 16px 64px}h1{font-size:24px;margin:0 0 4px}h2{font-size:17px;margin:28px 0 8px}
.sub{color:var(--mut);margin:0 0 18px}.note{color:var(--mut);font-size:13px}
.tiles{display:grid;grid-template-columns:repeat(auto-fit,minmax(200px,1fr));gap:10px}
.tile{background:var(--card);border:1px solid var(--line);border-radius:8px;padding:12px}.tile b{display:block;font-size:22px;font-variant-numeric:tabular-nums}
.tile span{color:var(--mut);font-size:13px}.bar{height:6px;background:var(--line);border-radius:3px;margin-top:8px;overflow:hidden;display:flex}
.bar i{display:block;height:100%}
.tabs{display:flex;gap:6px;margin:24px 0 10px}.tabs button{font:inherit;padding:6px 14px;border:1px solid var(--line);background:var(--card);color:var(--fg);border-radius:6px;cursor:pointer}
.tabs button[aria-selected=true]{border-color:var(--acc);color:var(--acc);font-weight:600}
.ctl{display:flex;flex-wrap:wrap;gap:8px;margin-bottom:8px}.ctl input,.ctl select{font:inherit;padding:6px 8px;border:1px solid var(--line);border-radius:6px;background:var(--card);color:var(--fg)}
.ctl input{flex:1 1 220px}.wrap{overflow-x:auto;border:1px solid var(--line);border-radius:8px;background:var(--card)}
table{border-collapse:collapse;width:100%;font-size:13px}th,td{padding:5px 10px;text-align:left;border-bottom:1px solid var(--line);white-space:nowrap}
th{position:sticky;top:0;background:var(--card);cursor:pointer;user-select:none;color:var(--mut);font-weight:600}td.n{text-align:right;font-variant-numeric:tabular-nums}
td.m{font-family:ui-monospace,Consolas,monospace}td.nm{white-space:normal;word-break:break-all;font-family:ui-monospace,Consolas,monospace}
.st{display:inline-block;width:8px;height:8px;border-radius:50%;margin-right:6px}.more{margin:10px 0;text-align:center}
.more button{font:inherit;padding:6px 14px;border:1px solid var(--line);background:var(--card);color:var(--fg);border-radius:6px;cursor:pointer}
dl{display:grid;grid-template-columns:max-content 1fr;gap:4px 14px;font-size:13px}dt{font-weight:600}dd{margin:0;color:var(--mut)}
</style></head><body><main>
<h1>Starsiege 1.000: function and class names</h1>
<p class="sub">Every function and class of the retail Starsiege 1.000 executable (Dynamix, 1999), with the name the reconstruction project has for it,
where that name comes from, and whether the function has been rebuilt. This is a reconstruction, not recovered source: names other than
the class names (which the exe itself contains) and the Tribes names are inferred, and many are guesses with a confidence number.</p>
<div class="tiles" id="tiles"></div>
<div class="tabs" role="tablist"><button role="tab" id="tf" aria-selected="true">Functions</button><button role="tab" id="tc" aria-selected="false">Classes</button><button role="tab" id="tk" aria-selected="false">Key</button></div>
<section id="pf"><div class="ctl"><input id="q" placeholder="search a name or address (e.g. Vehicle:: or 0x4796)"><select id="fs"></select><select id="fg"></select></div>
<p class="note" id="cnt"></p><div class="wrap"><table><thead><tr><th data-k="0">address</th><th data-k="1">size</th><th data-k="2">name</th><th data-k="3">name from</th><th data-k="4">conf.</th><th data-k="5">state</th></tr></thead><tbody id="tb"></tbody></table></div>
<div class="more"><button id="mr">show more</button></div></section>
<section id="pc" hidden><div class="ctl"><input id="qc" placeholder="search a class"><select id="fc"><option value="">all classes</option><option value="1">with named functions</option><option value="0">no named functions yet</option></select></div>
<p class="note" id="cntc"></p><div class="wrap"><table><thead><tr><th data-k="0">class</th><th data-k="1">size (B)</th><th data-k="2">bases</th><th data-k="3">named functions</th><th data-k="4">rebuilt</th><th data-k="5">rebuilt bytes</th></tr></thead><tbody id="tbc"></tbody></table></div>
<div class="more"><button id="mrc">show more</button></div>
<p class="note">Class names and sizes come from the exe's own run-time type information (certain). Function counts cover only functions whose name carries the class.</p></section>
<section id="pk" hidden><h2>Where a name comes from</h2><dl id="kg"></dl><h2>State</h2><dl id="ks"></dl>
<p class="note">Addresses are those of the unmodified retail 1.000 CD executable. Sizes are in bytes. "Bytes rebuilt" counts functions that a Borland C++ 5.02
build of the reconstruction reproduces exactly, inside an executable that is identical to retail outside its relocation table.</p></section>
</main><script>
const D=/*DATA*/;const F=D.f,C=D.c,G=Object.fromEntries(D.groups.map(g=>[g[0],g])),S=Object.fromEntries(D.states);
const col={matching:'var(--ok)',functional:'var(--fn)',lib:'var(--lib)',unstarted:'var(--un)'};
const fmt=n=>n.toLocaleString('en-US'),pc=(a,b)=>(100*a/b).toFixed(1)+'%',esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const fg=D.fig,st=fg.states;
const tiles=[[fmt(fg.named)+' / '+fmt(fg.functions),'functions with a name ('+pc(fg.named,fg.functions)+')'],
 [fmt(st.matching)+' / '+fmt(fg.functions),'functions rebuilt byte for byte'],
 [pc(fg.matching_bytes,fg.game_bytes),'of the game\'s function bytes rebuilt ('+fmt(fg.matching_bytes)+' of '+fmt(fg.game_bytes)+')'],
 [fmt(fg.classes),'classes in the exe ('+fmt(fg.classes_with_named_functions)+' with named functions)']];
document.getElementById('tiles').innerHTML=tiles.map((t,i)=>'<div class="tile"><b>'+t[0]+'</b><span>'+t[1]+'</span>'+(i==1?'<div class="bar">'+D.states.map(s=>'<i title="'+s[0]+' '+fmt(st[s[0]]||0)+'" style="width:'+(100*(st[s[0]]||0)/fg.functions)+'%;background:'+col[s[0]]+'"></i>').join('')+'</div>':'')+'</div>').join('');
const fs=document.getElementById('fs'),fgs=document.getElementById('fg');
fs.innerHTML='<option value="">every state</option>'+D.states.map(s=>'<option value="'+s[0]+'">'+s[0]+' ('+fmt(st[s[0]]||0)+')</option>').join('');
fgs.innerHTML='<option value="">every name source</option>'+D.groups.map(g=>'<option value="'+g[0]+'">'+g[1]+' ('+fmt(fg.sources[g[0]]||0)+')</option>').join('');
document.getElementById('kg').innerHTML=D.groups.map(g=>'<dt>'+g[1]+' ('+fmt(fg.sources[g[0]]||0)+')</dt><dd>'+g[2]+'</dd>').join('');
document.getElementById('ks').innerHTML=D.states.map(s=>'<dt><span class="st" style="background:'+col[s[0]]+'"></span>'+s[0]+' ('+fmt(st[s[0]]||0)+')</dt><dd>'+s[1]+'</dd>').join('');
function view(o){let list=o.src(),lim=500,sk=-1,sd=1;const tb=document.getElementById(o.tb),cnt=document.getElementById(o.cnt),mr=document.getElementById(o.mr);
 function draw(){const r=o.filter(list);cnt.textContent=fmt(r.length)+' of '+fmt(list.length)+' shown by the filter'+(r.length>lim?' (first '+fmt(lim)+')':'');
  tb.innerHTML=r.slice(0,lim).map(o.row).join('');mr.hidden=r.length<=lim}
 tb.closest('table').querySelectorAll('th').forEach(th=>th.onclick=()=>{const k=+th.dataset.k;sd=(sk==k)?-sd:1;sk=k;
  list=list.slice().sort((a,b)=>{let x=a[k],y=b[k];if(k==0&&o.hex){x=parseInt(x,16);y=parseInt(y,16)}if(x===''||x==null)x=typeof y=='number'?-1:'';if(y===''||y==null)y=typeof x=='number'?-1:'';
   if(!isNaN(+x)&&!isNaN(+y)&&x!==''&&y!==''){x=+x;y=+y}return x<y?-sd:x>y?sd:0});draw()});
 mr.onclick=()=>{lim+=2000;draw()};o.inputs.forEach(i=>document.getElementById(i).addEventListener('input',()=>{lim=500;draw()}));draw()}
view({src:()=>F,tb:'tb',cnt:'cnt',mr:'mr',hex:1,inputs:['q','fs','fg'],filter:l=>{const q=document.getElementById('q').value.trim().toLowerCase(),s=fs.value,g=fgs.value;
 return l.filter(r=>(!s||r[5]==s)&&(!g||r[3]==g)&&(!q||r[2].toLowerCase().includes(q)||r[0].includes(q)))},
 row:r=>'<tr><td class="m">'+r[0]+'</td><td class="n">'+fmt(r[1])+'</td><td class="nm">'+(esc(r[2])||'<span class="note">-</span>')+'</td><td>'+G[r[3]][1]+'</td><td class="n">'+r[4]+'</td><td><span class="st" style="background:'+col[r[5]]+'"></span>'+r[5]+'</td></tr>'});
view({src:()=>C,tb:'tbc',cnt:'cntc',mr:'mrc',inputs:['qc','fc'],filter:l=>{const q=document.getElementById('qc').value.trim().toLowerCase(),f=document.getElementById('fc').value;
 return l.filter(r=>(!q||r[0].toLowerCase().includes(q))&&(f===''||(f=='1')==(r[3]>0)))},
 row:r=>'<tr><td class="nm">'+esc(r[0])+'</td><td class="n">'+fmt(r[1])+'</td><td class="nm">'+esc(r[2])+'</td><td class="n">'+fmt(r[3])+'</td><td class="n">'+(r[3]?fmt(r[4])+' of '+fmt(r[3]):'')+'</td><td class="n">'+(r[5]?pc(r[6],r[5]):'')+'</td></tr>'});
const tabs={tf:'pf',tc:'pc',tk:'pk'};Object.keys(tabs).forEach(t=>document.getElementById(t).onclick=()=>{Object.keys(tabs).forEach(u=>{document.getElementById(u).setAttribute('aria-selected',u==t);document.getElementById(tabs[u]).hidden=u!=t})});
</script></body></html>
'''

if __name__ == '__main__':
    main()
