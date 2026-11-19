#!/usr/bin/env python3
"""Count lines that look like a phone number or a street address in text files, without printing the text itself.

Usage: python3 -I scripts/contact_scan.py FILE_OR_DIR... [--lines]
Owner's rule (2026-11-19, revised): community members' handles, public names and the e-mail addresses they published with their
handle are part of the history and are kept; phone numbers, physical addresses and anything shared with malicious intent are not published; memorials are preserved whole.
This prints per file: lines, e-mail addresses (kept; for information), phone-like lines, street-address-like lines, postal-like
lines. --lines adds the line numbers so a person can look; the matched text is never printed. A pattern hit is a candidate, not
a finding: dates, version numbers and ICQ numbers look like phone numbers. Future uses: before any export or publication of a
catalogue, register or log, by any of the three projects.
"""
import sys, os, re
PHONE = re.compile(r'(?<![\w./-])(?:\+?\d{1,2}[ .-])?\(?\d{3}\)?[ .-]\d{3}[ .-]\d{4}(?![\w-])')
STREET = re.compile(r'\b\d{1,5}\s+(?:[A-Z][\w.]*\s+){1,3}(?:Street|St|Avenue|Ave|Road|Rd|Boulevard|Blvd|Drive|Dr|Lane|Ln|Court|Ct|Way|Place|Pl)\b\.?', re.I)
POSTAL = re.compile(r'\b[A-Z]{2}\s+\d{5}(?:-\d{4})?\b|\b[A-Z]\d[A-Z]\s?\d[A-Z]\d\b|\bP\.?\s?O\.?\s+Box\s+\d+', re.I)
MAIL = re.compile(r'[\w.+-]+@[\w-]+(?:\.[\w-]+)+')
def files(a):
    for p in a:
        if os.path.isdir(p):
            for d, ds, fs in os.walk(p):
                ds[:] = [x for x in ds if x not in ('.git', '.venv', '__pycache__')]
                for f in fs: yield os.path.join(d, f)
        else: yield p
a = [x for x in sys.argv[1:] if x != '--lines']; show = '--lines' in sys.argv
print('%-46s %6s %6s %6s %6s %6s' % ('file', 'lines', 'email', 'phone', 'street', 'postal'))
tot = [0, 0, 0, 0]
for f in files(a):
    try: t = open(f, encoding='utf-8', errors='replace').read().split('\n')
    except OSError: continue
    h = {'p': [], 's': [], 'z': []}; m = 0
    for i, l in enumerate(t, 1):
        m += len(MAIL.findall(l))
        if PHONE.search(l): h['p'].append(i)
        if STREET.search(l): h['s'].append(i)
        if POSTAL.search(l): h['z'].append(i)
    print('%-46s %6d %6d %6d %6d %6d' % (f[-46:], len(t), m, len(h['p']), len(h['s']), len(h['z'])))
    if show and (h['p'] or h['s'] or h['z']): print('    phone lines %s street %s postal %s' % (h['p'][:20], h['s'][:20], h['z'][:20]))
    for k, v in zip(range(4), (m, len(h['p']), len(h['s']), len(h['z']))): tot[k] += v
print('%-46s %6s %6d %6d %6d %6d' % ('total', '', *tot))
