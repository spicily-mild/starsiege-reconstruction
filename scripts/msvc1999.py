"""msvc1999.py - reader for Dynamix's June 1999 MSVC 5.0 debug build of the Darkstar libraries (data/tribes_initial_80988cf).
This is compiler output (objects, libraries, PDBs), not source. Everything inferred is marked as such.
stdlib only; run with  python3 -I scripts/msvc1999.py ...   (data is untrusted: only read, never executed).

Usage:
  --build            write tables/msvc1999_symbols.csv from the 207 objects and 9 libraries
  CLASS              members of a class (from the symbols table) with signatures
  --find WORD        symbols whose decorated or qualified name contains WORD
  --type CLASS       a class from the PDB type records (tables/msvc1999_types.csv)

  --types-build / --locals-build / --build   regenerate tables/msvc1999_types.csv, _locals.csv + _class_sizes_seen.csv, _symbols.csv

Verified (gates, 2026-11-24):
  A  5978 distinct decorated names defined in the 207 objects (the 9 libraries add none): 5978 undecorate, 0 fail (kinds: member/virtual/
     static functions, ctors, dtors, operators, data, vftables, RTTI, string literals). 20 random signatures against the Tribes headers
     (scripts/probes/msvc1999_gate.py sigs): 16 agree with a declaration of the same class (parameter types read by eye), 4 could not be
     confirmed (2 have no declaration in the tree: implicit constructor, Persistent::Base::readVersion; 2 found only a same-named member
     of another class), 0 contradict. Inferred, not verified: access letters and const flags are taken from the decoration grammar.
  B  see scripts/probes/msvc1999_vs_tree.py.
  C  JG container verified from the bytes: page size at 0x2c, root page numbers at 0x3c, directory = u16 count, u16 pad, (u32 size, u32 pad) per
     stream, then u16 page numbers; the directory is consumed exactly. Stream 2 is the type stream: header 56 bytes (version 19961031,
     CodeView 5 leaves with 32-bit type indices, not 16-bit), records u16 length + u16 leaf. 12 of 13 PDBs read; dmitr.pdb has no type stream.
     dmitr.pdb and dmterr.pdb are longer than their header page count (read anyway). Gate (probes/msvc1999_gate.py types): 7086 of 7231 (98.0%)
     data-member names of PDB classes that have a same-named declaration in a Tribes header occur in that header's text; 0 of 1919 class/struct
     records have a decreasing member offset (the 145 misses are largely real differences, see the report file). PDBs are incremental: one
     class can have several records of different layout (older and newer compiles); the column ti is the type index, and
     tables/msvc1999_class_sizes_seen.csv says which record the objects (S_UDT symbols) used. Overloads of one name share a slot in the
     records (MSVC 5 marks all virtual): noted in the note column. Friend records and method bodies are not read.
  D  .debug$S of the 137 objects with debug info: 25708 rows (functions, parameters = positive ebp offsets, locals, register variables).

Implemented: COFF i386 object reader, COFF archive reader, own MSVC 5.0 name undecorator (members, templates, back-references,
operators, RTTI, vftables, function pointers; string literals and RTTI are kept with a coarse kind).
"""
import struct
def parse_coff(d):
    m,ns,ts,sp,nsym,osz,ch=struct.unpack_from('<HHIIIHH',d,0)
    if m!=0x14c or sp+nsym*18>len(d): return None
    st=sp+nsym*18; strtab=d[st:]
    secs=[]
    for i in range(ns):
        o=20+osz+i*40
        nm,vs,va,rs,rp,_,_,_,_,fl=struct.unpack_from('<8sIIIIIIHHI',d,o)
        if nm[0]==0x2f: pass
        secs.append((nm.rstrip(b'\0').decode('latin1'),rp,rs,fl))
    syms=[];i=0
    while i<nsym:
        o=sp+i*18
        n=d[o:o+8]
        if n[:4]==b'\0\0\0\0':
            off=struct.unpack('<I',n[4:])[0]; e=strtab.index(b'\0',off); name=strtab[off:e].decode('latin1')
        else: name=n.rstrip(b'\0').decode('latin1')
        val,sec,ty,cl,na=struct.unpack_from('<IhHBB',d,o+8)
        syms.append((name,val,sec,ty,cl)); i+=1+na
    return secs,syms,d
def parse_ar(d):
    assert d[:8]==b'!<arch>\n'
    pos=8; out=[]; longn=None
    while pos+60<=len(d):
        h=d[pos:pos+60]; name=h[:16].decode('latin1').strip(); size=int(h[48:58]); body=d[pos+60:pos+60+size]
        pos+=60+size+(size&1)
        if name=='/': continue
        if name=='//': longn=body; continue
        if name.startswith('/') and name[1:].isdigit() and longn is not None:
            o=int(name[1:]); e=min([x for x in (longn.find(b'\n',o),longn.find(b'\0',o),len(longn)) if x>=0]); name=longn[o:e].decode('latin1').rstrip('/')
        else: name=name.rstrip('/')
        out.append((name,body))
    return out

# ---- MSVC 5.0 undecorator ----

class Fail(Exception): pass

OPS = {'2':'operator new','3':'operator delete','4':'operator=','5':'operator>>','6':'operator<<','7':'operator!',
 '8':'operator==','9':'operator!=','A':'operator[]','B':'operator <conv>','C':'operator->','D':'operator*','E':'operator++',
 'F':'operator--','G':'operator-','H':'operator+','I':'operator&','J':'operator->*','K':'operator/','L':'operator%',
 'M':'operator<','N':'operator<=','O':'operator>','P':'operator>=','Q':'operator,','R':'operator()','S':'operator~',
 'T':'operator^','U':'operator|','V':'operator&&','W':'operator||','X':'operator*=','Y':'operator+=','Z':'operator-='}
OPS2 = {'0':'operator/=','1':'operator%=','2':'operator>>=','3':'operator<<=','4':'operator&=','5':'operator|=','6':'operator^=',
 '7':"`vftable'",'8':"`vbtable'",'9':"`vcall'",'A':"`typeof'",'B':"`local static guard'",'D':"`vbase destructor'",
 'E':"`vector deleting destructor'",'F':"`default constructor closure'",'G':"`scalar deleting destructor'",
 'H':"`vector constructor iterator'",'I':"`vector destructor iterator'",'J':"`vector vbase constructor iterator'",
 'K':"`virtual displacement map'",'L':"`eh vector constructor iterator'",'M':"`eh vector destructor iterator'",
 'N':"`eh vector vbase constructor iterator'",'O':"`copy constructor closure'",'S':"`local vftable'",
 'T':"`local vftable constructor closure'",'U':'operator new[]','V':'operator delete[]'}
PRIM = {'X':'void','C':'signed char','D':'char','E':'unsigned char','F':'short','G':'unsigned short','H':'int',
 'I':'unsigned int','J':'long','K':'unsigned long','M':'float','N':'double','O':'long double'}
PRIM_ = {'N':'bool','J':'__int64','K':'unsigned __int64','W':'wchar_t','D':'__int8','E':'unsigned __int8','F':'__int16',
 'G':'unsigned __int16','H':'__int32','I':'unsigned __int32','L':'__int128','M':'unsigned __int128'}
CALLCONV = {'A':'__cdecl','B':'__cdecl','C':'__pascal','D':'__pascal','E':'__thiscall','F':'__thiscall','G':'__stdcall',
 'H':'__stdcall','I':'__fastcall','J':'__fastcall','K':''}
CV = {'A':'','B':'const','C':'volatile','D':'const volatile'}
class Sym:  # result
    def __init__(s): s.kind='?'; s.access=''; s.virtual=False; s.static=False; s.cc=''; s.ret=''; s.params=None; s.const=False
    s_scope=''; s_name=''; s_type=''; s_extra=''
    s_ellipsis=False

class P:
    def __init__(s,t): s.t=t; s.i=0; s.names=[]; s.args=[]
    def peek(s,n=0): return s.t[s.i+n:s.i+n+1]
    def get(s):
        if s.i>=len(s.t): raise Fail('eof')
        c=s.t[s.i]; s.i+=1; return c
    def number(s):
        neg=False
        if s.peek()=='?': s.i+=1; neg=True
        c=s.get()
        if c.isdigit(): v=int(c)+1
        else:
            v=0
            while c!='@':
                if not 'A'<=c<='P': raise Fail('num')
                v=v*16+ord(c)-65; c=s.get()
        return -v if neg else v
    def ident(s):
        j=s.t.find('@',s.i)
        if j<0 or j==s.i: raise Fail('ident')
        r=s.t[s.i:j]; s.i=j+1; return r
    # name fragment -> (display, base)
    def frag(s):
        c=s.peek()
        if c.isdigit():
            s.i+=1; d=int(c)
            if d>=len(s.names): raise Fail('nameref')
            return s.names[d]
        if c=='?' and s.peek(1)=='$':
            s.i+=2
            sv=s.names; s.names=[]
            base=s.ident(); s.names.append((base,base))  # template's own base name is memoized in its scope
            args=[]
            while s.peek()!='@':
                args.append(s.targ())
            s.i+=1
            s.names=sv
            r=(base+'<'+', '.join(args)+'>',base)
        else:
            n=s.ident(); r=(n,n)
        if len(s.names)<10: s.names.append(r)
        return r
    def targ(s):
        if s.peek()=='$':
            s.i+=1; c=s.get()
            if c=='0': return str(s.number())
            if c=='1':
                # address of: ?name@@ type ...
                s.i+=0
                raise Fail('targ$1')
            raise Fail('targ$'+c)
        return s.type()
    def qname(s):
        parts=[]
        while True:
            if s.peek()=='@': s.i+=1; break
            if s.i>=len(s.t): raise Fail('qname eof')
            parts.append(s.frag())
        if not parts: raise Fail('empty')
        return parts   # innermost first
    def qname_opt(s):
        if s.peek()=='@': s.i+=1; return []
        return s.qname()
    def tname(s,kw):
        parts=s.qname(); return kw+' '+'::'.join(p[0] for p in reversed(parts))
    def type(s,memo=False):
        return s.type0()
    def argtype(s):
        c=s.peek()
        if c.isdigit():
            s.i+=1; d=int(c)
            if d>=len(s.args): raise Fail('argref')
            return s.args[d]
        st=s.i
        r=s.type0()
        if s.i-st>1 and len(s.args)<10: s.args.append(r)
        return r
    def type0(s):
        c=s.get()
        if c in PRIM: return PRIM[c]
        if c=='_':
            d=s.get()
            if d in PRIM_: return PRIM_[d]
            raise Fail('prim_'+d)
        if c in 'PQRS':
            if s.peek()=='6':
                s.i+=1; return s.functype()
            if s.peek()=='8':
                s.i+=1; cls=s.qname(); cv=s.get(); f=s.functype(member=True)
                return f.replace('(*)','('+'::'.join(p[0] for p in reversed(cls))+'::*)',1)
            cv=s.get()
            if cv not in CV: raise Fail('ptrcv')
            t=s.type_nomemo_or_ref()
            q=CV[cv]
            r=(q+' ' if q else '')+t+'*'
            if c=='Q': r+=' const'
            elif c=='R': r+=' volatile'
            elif c=='S': r+=' const volatile'
            return r
        if c in 'AB':
            cv=s.get()
            if cv not in CV: raise Fail('refcv')
            t=s.type_nomemo_or_ref(); q=CV[cv]
            return (q+' ' if q else '')+t+'&'
        if c=='U': return s.tname('struct')
        if c=='V': return s.tname('class')
        if c=='T': return s.tname('union')
        if c=='W':
            s.get(); return s.tname('enum')
        if c=='Y':
            n=s.number(); dims=[s.number() for _ in range(n)]
            el=s.type_nomemo_or_ref()
            return el+''.join('[%d]'%d for d in dims)
        if c=='?':
            cv=s.get()
            if cv not in CV: raise Fail('qualcv')
            t=s.type_nomemo_or_ref(); q=CV[cv]
            return (q+' ' if q else '')+t
        raise Fail('type '+c)
    def type_nomemo_or_ref(s):
        return s.type()
    def functype(s,member=False):
        cc=CALLCONV.get(s.get())
        if cc is None: raise Fail('cc')
        if member: pass
        ret=s.rettype()
        params,ell=s.arglist()
        if s.peek()=='Z': s.i+=1
        else: raise Fail('throw')
        return ret+' ('+cc+'*)('+', '.join(params)+(', ...' if ell else '')+')'
    def rettype(s):
        if s.peek()=='@': s.i+=1; return ''
        return s.type()
    def arglist(s):
        params=[]; ell=False
        if s.peek()=='X': s.i+=1; return [],False
        while True:
            c=s.peek()
            if c=='@': s.i+=1; break
            if c=='Z': s.i+=1; ell=True; break
            if c=='': raise Fail('arglist eof')
            params.append(s.argtype())
        return params,ell

def special_str(p):
    pass

def undecorate(d):
    """returns dict or raises Fail"""
    p=P(d)
    if p.get()!='?': raise Fail('noq')
    r=dict(kind='',scope='',name='',access='',virtual='',static='',cc='',ret='',params=None,const='',ellipsis='',note='')
    if d.startswith('??_C@_'):
        r.update(kind='string',name=decode_str(d)); return r
    if p.peek()=='?':
        p.i+=1
        c=p.get(); nm=None; spec=False
        if c=='_':
            c2=p.get()
            if c2=='R': return rtti(p,r)
            if c2=='_':
                c3=p.get()
                if c3 not in 'EF': raise Fail('__'+c3)
                ps=p.qname()
                r['scope']='::'.join(x[0] for x in reversed(ps[1:]))
                r['name']=("`dynamic initializer for '" if c3=='E' else "`dynamic atexit destructor for '")+ps[0][0]+"''"
                finish_fn(p,r); r['note']='special'; return r
            nm=OPS2.get(c2)
            if nm is None: raise Fail('op_'+c2)
            spec=nm.startswith('`')
        elif c in '01': pass
        else:
            nm=OPS.get(c)
            if nm is None: raise Fail('op'+c)
        parts=p.qname_opt()
        full='::'.join(x[0] for x in reversed(parts))
        r['scope']=full
        if c=='0': r['name']=parts[0][1]; r['note']='ctor'
        elif c=='1': r['name']='~'+parts[0][1]; r['note']='dtor'
        else: r['name']=nm; r['note']='special' if spec else 'operator'
        if c=='_' and c2 in '78':
            r['kind']='vftable' if c2=='7' else 'vbtable'
            if p.get()!='6': raise Fail('vf6')
            p.get()
            r['note']='bases:'+p.t[p.i:]
            return r
        finish_fn(p,r)
        if c=='B': r['name']='operator '+r['ret']
        return r
    parts=p.qname()
    r['name']=parts[0][0]; r['scope']='::'.join(x[0] for x in reversed(parts[1:]))
    c=p.get()
    if c in '0123':
        r['kind']='static data' if c!='3' else 'global data'
        r['access']={'0':'private','1':'protected','2':'public','3':''}[c]
        r['static']='static' if c!='3' else ''
        t=p.type(); cv=p.get()
        if cv not in CV: raise Fail('datacv')
        r['ret']=t; r['const']=CV[cv]
        if p.i!=len(p.t): raise Fail('trailing')
        return r
    if c in '45': raise Fail('localstatic')
    p.i-=1
    finish_fn(p,r)
    return r

def decode_str(d):
    """??_C@_0<len>@<hash>@<chars>@ -> the literal text (inferred decoding: ?0 , ?1 / ?2 \\ ?3 : ?4 . ?5 space ?6 \\n ?7 \\t ?8 ' ?9 -, ?$XY hex)"""
    try:
        body = d[d.index('@', 8) + 1:]
        body = body[body.index('@') + 1:]
        body = body[:-1] if body.endswith('@') else body
        out = []; i = 0
        tab = {'0': ',', '1': '/', '2': '\\', '3': ':', '4': '.', '5': ' ', '6': '\n', '7': '\t', '8': "'", '9': '-'}
        while i < len(body):
            c = body[i]
            if c == '?':
                n = body[i + 1]
                if n == '$': out.append(chr((ord(body[i + 2]) - 65) * 16 + ord(body[i + 3]) - 65)); i += 4; continue
                out.append(tab.get(n, '?' + n)); i += 2; continue
            out.append(c); i += 1
        return 'string literal ' + repr(''.join(out).rstrip('\x00'))
    except Exception:
        return 'string literal (undecoded)' 

def rtti(p,r):
    c=p.get()
    r['kind']='rtti'
    if c=='0':
        t=p.type(); r['name']="`RTTI Type Descriptor'"; r['scope']=t
        if p.get()!='@' or p.get()!='8': raise Fail('r0end')
        return r
    if c=='1':
        nums=[p.number() for _ in range(4)]
        parts=p.qname()
        r['name']="`RTTI Base Class Descriptor at (%s)'"%','.join(map(str,nums)); r['scope']='::'.join(x[0] for x in reversed(parts))
        if p.get()!='8': raise Fail('r1end')
        return r
    if c in '234':
        parts=p.qname()
        r['name']={'2':"`RTTI Base Class Array'",'3':"`RTTI Class Hierarchy Descriptor'",'4':"`RTTI Complete Object Locator'"}[c]
        r['scope']='::'.join(x[0] for x in reversed(parts))
        rest=p.t[p.i:]
        if c=='4':
            if rest!='6B@': raise Fail('r4end')
        elif rest!='8': raise Fail('r23end')
        return r
    raise Fail('R'+c)

def finish_fn(p,r):
    c=p.get()
    if c<'A' or c>'Z': raise Fail('fnletter')
    if c in 'YZ':
        r['access']=''; r['static']='static?'; r['static']=''; kind='global'
        has_this=False
    else:
        k=(ord(c)-65)//2
        r['access']=['private','private','private','private','protected','protected','protected','protected','public','public','public','public'][k]
        typ=k%4   # 0 normal 1 static 2 virtual 3 thunk
        r['virtual']='virtual' if typ==2 else ''
        r['static']='static' if typ==1 else ''
        has_this = typ!=1
        if typ==3:
            p.number()
    if c in 'YZ': r['access']=''
    if has_this:
        cv=p.get()
        if cv not in CV: raise Fail('thiscv')
        r['const']=CV[cv]
    cc=CALLCONV.get(p.get())
    if cc is None: raise Fail('cc')
    r['cc']=cc
    r['ret']=p.rettype()
    params,ell=p.arglist()
    r['params']=params; r['ellipsis']='1' if ell else ''
    if p.peek()=='Z': p.i+=1
    else: raise Fail('throw')
    if p.i!=len(p.t): raise Fail('trailing:'+p.t[p.i:])
    r['kind']='function'

# ---- tables ----
import sys, os, glob, csv, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, 'data', 'tribes_initial_80988cf')
SYMCSV = os.path.join(ROOT, 'tables', 'msvc1999_symbols.csv')
COLS = ['folder', 'obj', 'decorated', 'qualified', 'scope', 'name', 'kind', 'access', 'virtual', 'static',
        'callconv', 'return_type', 'parameters', 'const', 'in_libs', 'flag']

def kind_of(r):
    k = r['kind']
    if k != 'function': return {'static data': 'static data member' if r['scope'] else 'global data'}.get(k, k)
    n = r['note']
    if n == 'ctor': return 'constructor'
    if n == 'dtor': return 'destructor'
    if n == 'special': return 'compiler-generated'
    if n == 'operator': return 'operator'
    if not r['scope']: return 'global function'
    if not r['access']: return 'namespace function'
    if r['virtual']: return 'virtual function'
    if r['static']: return 'static member function'
    return 'member function'

def collect():
    """[(folder, obj, [(decorated, section)...])] from loose objects and library members."""
    out = []; libsyms = collections.defaultdict(set)   # folder -> {(objname-less) decorated}
    libs = {}
    for f in sorted(glob.glob(BASE + '/**/*.obj', recursive=True)):
        rel = os.path.relpath(f, BASE).replace(os.sep, '/')
        parts = rel.split('/')
        folder = '/'.join(parts[:2]); obj = '/'.join(parts[2:])
        r = parse_coff(open(f, 'rb').read())
        if r is None: continue
        out.append((folder, obj, 'obj', [s[0] for s in r[1] if s[0].startswith('?') and s[2] > 0]))
    for f in sorted(glob.glob(BASE + '/**/*.lib', recursive=True)):
        rel = os.path.relpath(f, BASE).replace(os.sep, '/'); parts = rel.split('/')
        folder = '/'.join(parts[:2]); lib = parts[-1]
        for nm, body in parse_ar(open(f, 'rb').read()):
            r = parse_coff(body)
            if r is None: continue
            syms = [s[0] for s in r[1] if s[0].startswith('?') and s[2] > 0]
            out.append((folder, lib + '(' + nm + ')', 'lib', syms))
            libs.setdefault(folder, lib)
    return out

def build_rows():
    items = collect(); inlib = collections.defaultdict(set)
    for folder, obj, src, syms in items:
        if src == 'lib':
            for d in syms: inlib[d].add(obj.split('(')[0])
    rows = []; seen = set(); nfail = 0
    for folder, obj, src, syms in items:
        for d in sorted(set(syms)):
            key = (folder, d, obj if src == 'obj' else None)
            if src == 'lib':
                if (folder, d) in seen: continue   # same name already listed from a loose object of the folder
            else: seen.add((folder, d))
            try:
                r = undecorate(d); flag = ''
            except Fail as e:
                r = dict(kind='', scope='', name='', access='', virtual='', static='', cc='', ret='', params=None, const='', note=''); flag = 'undecorate-failed: ' + str(e)
            except Exception as e:
                r = dict(kind='', scope='', name='', access='', virtual='', static='', cc='', ret='', params=None, const='', note=''); flag = 'undecorate-error: ' + repr(e)
            q = (r['scope'] + '::' if r['scope'] else '') + r['name'] if not flag else ''
            params = '' if r['params'] is None else ', '.join(r['params']) + (', ...' if r.get('ellipsis') else '') if r['params'] or r.get('ellipsis') else ('void' if r['params'] == [] else '')
            rows.append(dict(folder=folder, obj=obj, decorated=d, qualified=q, scope=r['scope'], name=r['name'],
                             kind=kind_of(r) if not flag else '', access=r['access'], virtual=r['virtual'], static=r['static'],
                             callconv=r['cc'], return_type=r['ret'], parameters=params, const=r['const'],
                             in_libs=';'.join(sorted(inlib.get(d, ()))), flag=flag))
    return rows

def load_rows():
    with open(SYMCSV, newline='') as f: return list(csv.DictReader(f))

def main(argv):
    if len(argv) < 2 or argv[1] in ('-h', '--help'): print(__doc__); return
    if argv[1] == '--build':
        rows = build_rows()
        with open(SYMCSV, 'w', newline='') as f:
            w = csv.DictWriter(f, COLS); w.writeheader(); w.writerows(rows)
        bad = [r for r in rows if r['flag']]
        print('rows', len(rows), 'undecorate failures', len(bad))
        c = collections.Counter(r['kind'] for r in rows); print(dict(c))
        return
    if argv[1] == '--find':
        w = argv[2].lower()
        for r in load_rows():
            if w in r['decorated'].lower() or w in r['qualified'].lower():
                print(r['folder'].split('/')[-1], r['kind'], r['access'], r['qualified'], '(' + r['parameters'] + ')', r['const'], '->', r['return_type'])
        return
    if argv[1] == '--locals-build': return build_locals()
    if argv[1] == '--types-build': return build_types()
    if argv[1] == '--type': return type_main(argv[2:])
    cls = argv[1]
    seen = set()
    for r in sorted(load_rows(), key=lambda r: (r['scope'], r['name'])):
        if r['decorated'] in seen: continue
        seen.add(r['decorated'])
        if r['scope'] == cls or r['scope'].endswith('::' + cls) or r['scope'].split('<')[0] == cls:
            if r['kind'] in ('rtti', 'string'): continue
            print('%-10s %-9s %s%s%s %s::%s(%s)%s' % (r['kind'][:10], r['access'], 'virtual ' if r['virtual'] else '', 'static ' if r['static'] else '',
                  (r['return_type'] + ' ') if r['return_type'] else '', r['scope'], r['name'], r['parameters'], ' const' if r['const'] else ''))


# ---- PDB 2.00 (JG container) and the CodeView type stream ----
def read_pdb(path):
    """JG container: 44-byte signature, u32 page size, u16 free-list page, u16 page count, u32 root size, u32 reserved,
    then the root page numbers (u16). The root is u16 nStreams, u16 pad, nStreams*(u32 size, u32 pointer), then the page numbers
    (u16) of every stream in order. Stream 2 is the type stream."""
    d = open(path, 'rb').read()
    if not d.startswith(b'Microsoft C/C++ program database 2.00\r\n\x1aJG'): raise ValueError('not a JG pdb: ' + path)
    ps, fl, npages, rsz, res = struct.unpack_from('<IHHII', d, 44)
    if npages * ps > len(d): raise ValueError('file shorter than its page count')
    # (dmitr.pdb and dmterr.pdb are longer than their header page count; the directory is read anyway and checked below)
    nroot = (rsz + ps - 1) // ps
    rp = struct.unpack_from('<%dH' % nroot, d, 60)
    root = b''.join(d[p * ps:(p + 1) * ps] for p in rp)[:rsz]
    n, _ = struct.unpack_from('<HH', root, 0)
    ents = [struct.unpack_from('<Ii', root, 4 + 8 * i) for i in range(n)]
    o = 4 + 8 * n; streams = []
    for sz, _ in ents:
        if sz <= 0: streams.append(b''); continue
        k = (sz + ps - 1) // ps; pg = struct.unpack_from('<%dH' % k, root, o); o += 2 * k
        streams.append(b''.join(d[p * ps:(p + 1) * ps] for p in pg)[:sz])
    if o != len(root): raise ValueError('stream directory not fully consumed')
    return streams, ps

BASICT = {0x03: 'void', 0x08: 'HRESULT', 0x10: 'signed char', 0x11: 'short', 0x12: 'long', 0x13: '__int64', 0x20: 'unsigned char',
          0x21: 'unsigned short', 0x22: 'unsigned long', 0x23: 'unsigned __int64', 0x30: 'bool', 0x31: 'bool16', 0x32: 'bool32',
          0x40: 'float', 0x41: 'double', 0x42: 'long double', 0x70: 'char', 0x71: 'wchar_t', 0x72: 'short', 0x73: 'unsigned short',
          0x74: 'int', 0x75: 'unsigned int', 0x76: '__int64', 0x77: 'unsigned __int64', 0x00: '<notype>'}
CALLC = {0: 'cdecl', 1: 'pascal', 2: 'fastcall', 3: 'stdcall', 4: 'fastcall', 5: 'stdcall', 7: 'thiscall', 8: 'thiscall', 11: 'thiscall'}

class TPI:
    def __init__(s, stream):
        ver, hsz, mn, mx, dsz = struct.unpack_from('<IIIII', stream, 0)
        s.version, s.min, s.max = ver, mn, mx
        s.recs = []   # (leaf, body)
        o = hsz; end = hsz + dsz
        while o + 4 <= end:
            l, leaf = struct.unpack_from('<HH', stream, o)
            s.recs.append((leaf, stream[o + 4:o + 2 + l])); o += 2 + l
        if o != end: raise ValueError('type records do not end at the stream data end')
        s.memo = {}
    def rec(s, ti):
        i = ti - s.min
        return s.recs[i] if 0 <= i < len(s.recs) else None
    @staticmethod
    def num(b, o):
        v = struct.unpack_from('<H', b, o)[0]; o += 2
        if v < 0x8000: return v, o
        fmt = {0x8000: '<b', 0x8001: '<h', 0x8002: '<H', 0x8003: '<i', 0x8004: '<I', 0x8009: '<q', 0x800a: '<Q'}.get(v)
        if not fmt: raise ValueError('numeric leaf %x' % v)
        sz = struct.calcsize(fmt); return struct.unpack_from(fmt, b, o)[0], o + sz
    @staticmethod
    def pstr(b, o):
        n = b[o]; return b[o + 1:o + 1 + n].decode('latin1'), o + 1 + n
    def tname(s, ti, depth=0):
        if ti in s.memo: return s.memo[ti]
        r = s._tname(ti, depth); s.memo[ti] = r; return r
    def _tname(s, ti, depth):
        if depth > 12: return '...'
        if ti < s.min:
            base = BASICT.get(ti & 0xff, 'T_%02x' % (ti & 0xff)); mode = (ti >> 8) & 7
            return base + ('*' if mode else '')
        r = s.rec(ti)
        if r is None: return '<ti %x>' % ti
        leaf, b = r
        if leaf == 0x1001:
            t, attr = struct.unpack_from('<IH', b, 0)
            return ('const ' if attr & 1 else '') + ('volatile ' if attr & 2 else '') + s.tname(t, depth + 1)
        if leaf == 0x1002:
            t, attr = struct.unpack_from('<II', b, 0); mode = (attr >> 5) & 7
            q = (' const' if attr & 0x400 else '') + (' volatile' if attr & 0x200 else '')
            if mode in (2, 3):
                cls, = struct.unpack_from('<I', b, 8); return s.tname(t, depth + 1) + ' ' + s.tname(cls, depth + 1) + '::*' + q
            return s.tname(t, depth + 1) + ('&' if mode == 1 else '*') + q
        if leaf == 0x1003:
            et, it = struct.unpack_from('<II', b, 0); sz, o = s.num(b, 8)
            esz = s.sizeof(et)
            n = sz // esz if esz else '?'
            return s.tname(et, depth + 1) + '[%s]' % n
        if leaf in (0x1004, 0x1005, 0x1006):
            cnt, prop = struct.unpack_from('<HH', b, 0)
            o = 4 + (12 if leaf != 0x1006 else 4); sz, o = s.num(b, o); nm, o = s.pstr(b, o); return nm
        if leaf == 0x1007:
            cnt, prop, ut, fl = struct.unpack_from('<HHII', b, 0); nm, o = s.pstr(b, 12); return nm
        if leaf in (0x1008, 0x1009):
            return s.proto(ti, depth)
        if leaf == 0x1205:
            t, ln, pos = struct.unpack_from('<IBB', b, 0); return s.tname(t, depth + 1) + ':%d' % ln
        if leaf == 0x000a: return 'vtshape'
        return '<leaf %x>' % leaf
    def sizeof(s, ti):
        if ti < s.min:
            base = ti & 0xff; mode = (ti >> 8) & 7
            if mode: return 4
            return {0x10: 1, 0x11: 2, 0x12: 4, 0x13: 8, 0x20: 1, 0x21: 2, 0x22: 4, 0x23: 8, 0x30: 1, 0x40: 4, 0x41: 8, 0x42: 10, 0x70: 1, 0x71: 2,
                    0x72: 2, 0x73: 2, 0x74: 4, 0x75: 4, 0x76: 8, 0x77: 8}.get(base, 0)
        r = s.rec(ti)
        if not r: return 0
        leaf, b = r
        if leaf == 0x1001: return s.sizeof(struct.unpack_from('<I', b, 0)[0])
        if leaf == 0x1002: return 4
        if leaf == 0x1003: return s.num(b, 8)[0]
        if leaf in (0x1004, 0x1005): return s.num(b, 16)[0]
        if leaf == 0x1006: return s.num(b, 8)[0]
        if leaf == 0x1007: return s.sizeof(struct.unpack_from('<I', b, 4)[0])
        return 0
    def proto(s, ti, depth=0):
        leaf, b = s.rec(ti)
        if leaf == 0x1008:
            rv, cc, res, n, al = struct.unpack_from('<IBBHI', b, 0); cls = None
        else:
            rv, cls, this, cc, res, n, al, adj = struct.unpack_from('<IIIBBHII', b, 0)
        args = []
        a = s.rec(al)
        if a and a[0] == 0x1201:
            cnt, = struct.unpack_from('<I', a[1], 0); args = [s.tname(t, depth + 1) for t in struct.unpack_from('<%dI' % cnt, a[1], 4)]
        return '%s (%s)(%s)' % (s.tname(rv, depth + 1), CALLC.get(cc, 'cc%d' % cc), ', '.join(args))
    def fields(s, ti):
        """flatten a field list (following LF_INDEX continuations) -> list of dicts"""
        out = []
        while ti:
            r = s.rec(ti)
            if not r or r[0] != 0x1203: break
            b = r[1]; o = 0; nxt = 0
            while o < len(b):
                if b[o] >= 0xf0: o += b[o] & 0x0f; continue
                lf, = struct.unpack_from('<H', b, o); o += 2
                if lf == 0x1400:   # LF_BCLASS
                    attr, t = struct.unpack_from('<HI', b, o); off, o = s.num(b, o + 6); out.append(dict(k='base', attr=attr, type=t, off=off))
                elif lf in (0x1401, 0x1402):
                    attr, t, vbp = struct.unpack_from('<HII', b, o); vbpoff, o = s.num(b, o + 10); vboff, o = s.num(b, o)
                    out.append(dict(k='vbase', attr=attr, type=t, off=vboff, vbptr=vbp, vbpoff=vbpoff, indirect=lf == 0x1402))
                elif lf == 0x0403:
                    attr, = struct.unpack_from('<H', b, o); v, o = s.num(b, o + 2); nm, o = s.pstr(b, o); out.append(dict(k='enumerator', attr=attr, name=nm, value=v))
                elif lf == 0x1404:
                    nxt, = struct.unpack_from('<I', b, o + 2); o += 6
                elif lf == 0x1405:
                    attr, t = struct.unpack_from('<HI', b, o); off, o = s.num(b, o + 6); nm, o = s.pstr(b, o); out.append(dict(k='member', attr=attr, type=t, off=off, name=nm))
                elif lf == 0x1406:
                    attr, t = struct.unpack_from('<HI', b, o); nm, o = s.pstr(b, o + 6); out.append(dict(k='static', attr=attr, type=t, name=nm))
                elif lf == 0x1407:
                    cnt, ml = struct.unpack_from('<HI', b, o); nm, o = s.pstr(b, o + 6)
                    mr = s.rec(ml); mb = mr[1]; p = 0
                    for _ in range(cnt):
                        attr, pad, t = struct.unpack_from('<HHI', mb, p); p += 8; vo = None
                        if (attr >> 2) & 7 in (4, 6): vo, = struct.unpack_from('<I', mb, p); p += 4
                        out.append(dict(k='method', attr=attr, type=t, name=nm, vo=vo))
                elif lf == 0x140b:
                    attr, t = struct.unpack_from('<HI', b, o); o += 6; vo = None
                    if (attr >> 2) & 7 in (4, 6): vo, = struct.unpack_from('<I', b, o); o += 4
                    nm, o = s.pstr(b, o); out.append(dict(k='method', attr=attr, type=t, name=nm, vo=vo))
                elif lf == 0x1408:
                    t, = struct.unpack_from('<I', b, o + 2); nm, o = s.pstr(b, o + 6); out.append(dict(k='nested', type=t, name=nm))
                elif lf == 0x1409:
                    t, = struct.unpack_from('<I', b, o + 2); o += 6; out.append(dict(k='vfptr', type=t))
                elif lf == 0x140a: o += 6
                elif lf == 0x140c: o += 10
                elif lf == 0x1403: o += 6; nm, o = s.pstr(b, o)
                else: raise ValueError('field leaf %x' % lf)
            ti = nxt
        return out
    def classes(s):
        """-> list of dict(kind,name,size,prop,field,ti) for complete (non-forward) class/struct/union/enum records"""
        out = []
        for i, (leaf, b) in enumerate(s.recs):
            ti = s.min + i
            if leaf in (0x1004, 0x1005):
                cnt, prop, fld, der, vsh = struct.unpack_from('<HHIII', b, 0); sz, o = s.num(b, 16); nm, o = s.pstr(b, o)
                if prop & 0x80: continue
                out.append(dict(kind='class' if leaf == 0x1004 else 'struct', name=nm, size=sz, prop=prop, field=fld, ti=ti, vshape=vsh))
            elif leaf == 0x1006:
                cnt, prop, fld = struct.unpack_from('<HHI', b, 0); sz, o = s.num(b, 8); nm, o = s.pstr(b, o)
                if prop & 0x80: continue
                out.append(dict(kind='union', name=nm, size=sz, prop=prop, field=fld, ti=ti, vshape=0))
            elif leaf == 0x1007:
                cnt, prop, ut, fld = struct.unpack_from('<HHII', b, 0); nm, o = s.pstr(b, 12)
                if prop & 0x80: continue
                out.append(dict(kind='enum', name=nm, size=s.sizeof(ut), prop=prop, field=fld, ti=ti, vshape=0))
        return out

ACCESS = {1: 'private', 2: 'protected', 3: 'public'}
TYPCSV = os.path.join(ROOT, 'tables', 'msvc1999_types.csv')
TCOLS = ['pdb', 'class', 'kind', 'size', 'member', 'offset', 'type', 'note', 'ti']

def pdb_files():
    return sorted(glob.glob(BASE + '/**/*.pdb', recursive=True))

def type_records(path):
    """-> (pdb name, [(class dict, body rows [(member, offset, type, note)])]); records of the same name, size and data members
    (one per translation unit that saw the class) are merged into the one with most entries."""
    streams, ps = read_pdb(path)
    if len(streams) < 3 or not streams[2]: raise ValueError('no type stream (stream 2 is empty)')
    t = TPI(streams[2])
    pdb = os.path.relpath(path, BASE).replace(os.sep, '/')
    best = collections.OrderedDict()
    for c in t.classes():
        fl = t.fields(c['field']) if c['field'] else []
        body = []
        for f in fl:
            k = f['k']
            acc = ACCESS.get(f.get('attr', 0) & 3, '') if 'attr' in f else ''
            if k == 'member': body.append((f['name'], f['off'], t.tname(f['type']), acc))
            elif k == 'base': body.append(('<base>', f['off'], t.tname(f['type']), acc + ' base class'))
            elif k == 'vbase': body.append(('<virtual base>', f['off'], t.tname(f['type']), acc + ' virtual base (vbptr offset %d, vbtable index %d)' % (f['vbpoff'], f['off'])))
            elif k == 'enumerator': body.append((f['name'], f['value'], '', 'enumerator'))
            elif k == 'static': body.append((f['name'], '', t.tname(f['type']), acc + ' static member'))
            elif k == 'vfptr': body.append(('<vfptr>', '', t.tname(f['type']), 'vtable pointer'))
            elif k == 'method':
                mp = (f['attr'] >> 2) & 7
                if mp in (1, 4, 5, 6):
                    try: sig_ = t.proto(f['type'])
                    except Exception: sig_ = '?'
                    note = acc + {1: ' virtual (override of an inherited slot; the record gives no offset)', 4: ' virtual (introduces a slot)',
                                  5: ' pure virtual (override)', 6: ' pure virtual (introduces a slot)'}[mp]
                    body.append((f['name'], ('vtable+%d' % f['vo']) if f['vo'] is not None else '', sig_, note))
        slotcount = collections.Counter((m[0], m[1]) for m in body if str(m[1]).startswith('vtable'))
        body = [(m[0], m[1], m[2], m[3] + (' [overload set of %d shares this slot: MSVC 5 marks every overload of the name virtual (inferred); only one is]' % slotcount[(m[0], m[1])] if slotcount.get((m[0], m[1]), 0) > 1 else '')) for m in body]
        data = tuple(m for m in body if 'virtual' not in m[3])
        key = (c['name'], c['kind'], c['size'], data)
        if key not in best or len(body) > len(best[key][1]): best[key] = (c, body)
    return pdb, list(best.values())

def type_rows(path):
    pdb, recs = type_records(path); rows = []
    for c, body in recs:
        if not body: rows.append(dict(pdb=pdb, **{'class': c['name']}, kind=c['kind'], size=c['size'], member='', offset='', type='', note='no members', ti='0x%x' % c['ti']))
        for m in body:
            rows.append({'pdb': pdb, 'class': c['name'], 'kind': c['kind'], 'size': c['size'], 'member': m[0], 'offset': m[1], 'type': m[2], 'note': m[3], 'ti': '0x%x' % c['ti']})
    return rows

def build_types():
    allrows = []
    for p in pdb_files():
        try: allrows += type_rows(p)
        except Exception as e: print('FAILED', p, repr(e))
    with open(TYPCSV, 'w', newline='') as f:
        w = csv.DictWriter(f, TCOLS); w.writeheader(); w.writerows(allrows)
    print('type rows', len(allrows), 'classes', len({(r['pdb'], r['class'], r['size']) for r in allrows}))

def type_main(a):
    cls = a[0]; rows = [r for r in csv.DictReader(open(TYPCSV, newline='')) if r['class'] == cls or r['class'].endswith('::' + cls)]
    if not rows: print('no such class in', TYPCSV); return
    last = None
    for r in rows:
        k = (r['pdb'], r['class'], r['size'])
        if k != last:
            print('\n%s %s  size %s  (%s)' % (r['kind'], r['class'], r['size'], r['pdb'])); last = k
        if r['member'] or r['type']:
            print('  %-8s %-28s %-40s %s' % (r['offset'], r['member'], r['type'], r['note']))


# ---- .debug$S: functions, parameters and locals; class sizes as the objects saw them ----
LOCCSV = os.path.join(ROOT, 'tables', 'msvc1999_locals.csv')
SIZECSV = os.path.join(ROOT, 'tables', 'msvc1999_class_sizes_seen.csv')
_pdb_cache = {}

def pdb_index():
    """lower-case relative path (darkstar/...) -> absolute path"""
    return {os.path.relpath(p, BASE).replace(os.sep, '/').lower(): p for p in pdb_files()}

def get_tpi(path):
    if path not in _pdb_cache:
        try:
            st, ps = read_pdb(path)
            info = struct.unpack_from('<III', st[1], 0) if len(st) > 1 and len(st[1]) >= 12 else (0, 0, 0)
            _pdb_cache[path] = (TPI(st[2]) if len(st) > 2 and st[2] else None, info)
        except Exception:
            _pdb_cache[path] = (None, (0, 0, 0))
    return _pdb_cache[path]

def obj_typeserver(d, secs):
    for nm, rp, rs, fl in secs:
        if nm == '.debug$T' and rs >= 12:
            b = d[rp:rp + rs]
            l, leaf = struct.unpack_from('<HH', b, 4)
            if leaf == 0x16:
                sig, age = struct.unpack_from('<II', b, 8); path = b[17:17 + b[16]].decode('latin1')
                return sig, age, path
    return None

def debug_s_records(d, secs):
    first = True
    for nm, rp, rs, fl in secs:
        if nm != '.debug$S': continue
        b = d[rp:rp + rs]; o = 0
        if first and b[:4] == b'\x02\x00\x00\x00': o = 4
        first = False
        while o + 4 <= len(b):
            l, t = struct.unpack_from('<HH', b, o)
            yield t, b[o + 4:o + 2 + l]; o += 2 + l

def locals_for_object(path, pidx, out_rows, sizes):
    d = open(path, 'rb').read(); r = parse_coff(d)
    if r is None: return 'bad coff'
    secs = r[0]; ts = obj_typeserver(d, secs)
    if not ts: return 'no typeserver'
    sig, age, tpath = ts
    rel = tpath.replace('\\', '/').lower()
    cand = [k for k in pidx if rel.endswith(k[len('darkstar/'):]) or k.endswith(rel.split('tribes/', 1)[-1])]
    tpi = None; info = (0, 0, 0)
    if cand: tpi, info = get_tpi(pidx[cand[0]])
    rel_obj = os.path.relpath(path, BASE).replace(os.sep, '/')
    func = None; n = 0
    for t, b in debug_s_records(d, secs):
        try:
            if t in (0x100a, 0x100b):
                (pa, pe, pn, plen, ds, de, typ, off, seg, fl), o = struct.unpack_from('<IIIIIIIIHB', b, 0), 35  # 35 = 7*4 + 4 + 2 + 1
                nm, o = TPI.pstr(b, o); func = nm; n += 1
                out_rows['loc'].append((rel_obj, nm, '<function>', 'function', '', tpi.proto(typ) if tpi is not None and typ >= tpi.min and tpi.rec(typ) and tpi.rec(typ)[0] in (0x1008, 0x1009) else ''))
            elif t == 0x1003 and tpi is not None:   # S_UDT: the complete record of a type this object used
                typ, = struct.unpack_from('<I', b, 0); rec = tpi.rec(typ) if typ >= tpi.min else None
                if rec and rec[0] in (0x1004, 0x1005, 0x1006):
                    nm, o = TPI.pstr(b, 4); csz = tpi.sizeof(typ)
                    out_rows['size'].add((rel_obj, os.path.basename(pidx[cand[0]]), tpi.tname(typ), csz, typ))
            elif func is not None and t == 0x1006:
                off, typ = struct.unpack_from('<iI', b, 0); nm, o = TPI.pstr(b, 8)
                out_rows['loc'].append((rel_obj, func, nm, 'parameter' if off > 0 else 'local', 'ebp%+d' % off, tpi.tname(typ) if tpi is not None else '?%x' % typ))
            elif func is not None and t == 0x1001:
                typ, reg = struct.unpack_from('<IH', b, 0); nm, o = TPI.pstr(b, 6)
                out_rows['loc'].append((rel_obj, func, nm, 'register variable', 'reg%d' % reg, tpi.tname(typ) if tpi is not None else '?%x' % typ))
            elif func is not None and t == 0x100d:
                off, typ, reg = struct.unpack_from('<IIH', b, 0); nm, o = TPI.pstr(b, 10)
                out_rows['loc'].append((rel_obj, func, nm, 'register-relative', 'reg%d%+d' % (reg, struct.unpack('<i', struct.pack('<I', off))[0]), tpi.tname(typ) if tpi is not None else '?%x' % typ))
        except Exception as e:
            out_rows['err'] += 1
    return None

def build_locals():
    pidx = pdb_index(); rows = {'loc': [], 'size': set(), 'err': 0}; skipped = collections.Counter(); nobj = 0
    for f in sorted(glob.glob(BASE + '/**/*.obj', recursive=True)):
        res = locals_for_object(f, pidx, rows, rows['size'] and rows or rows)
        if res: skipped[res] += 1
        else: nobj += 1
    with open(LOCCSV, 'w', newline='') as fh:
        w = csv.writer(fh); w.writerow(['obj', 'function', 'name', 'kind', 'location', 'type']); w.writerows(rows['loc'])
    cs = collections.defaultdict(lambda: collections.defaultdict(set))
    for obj, pdbn, cls, size, ti in rows['size']: cs[cls][(size, pdbn, '0x%x' % ti)].add(obj)
    with open(SIZECSV, 'w', newline='') as fh:
        w = csv.writer(fh); w.writerow(['class', 'size', 'pdb', 'ti', 'n_objects', 'example_object'])
        for cls in sorted(cs):
            for key in sorted(cs[cls]): w.writerow([cls, key[0], key[1], key[2], len(cs[cls][key]), sorted(cs[cls][key])[0]])
    print('objects with debug info read', nobj, 'skipped', dict(skipped), 'symbol rows', len(rows['loc']), 'record errors', rows['err'], 'classes with sizes', len(cs))

if __name__ == '__main__': main(sys.argv)
