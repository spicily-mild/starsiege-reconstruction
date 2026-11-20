"""Build a leftovers job (sonnet pass) from the DIFF/ERROR rows of earlier twin jobs.

usage: python3 -I scripts/twin_leftovers.py NAME JOB [JOB ...]
  reads work/twins/results.csv (last row per address wins) and work/twins/jobs/JOB.md,
  writes work/twins/jobs/NAME.md with each leftover's target section and its earlier attempt.
Made 2026-11-20 for left2 (left1 was built by hand the same way: PROGRESS_LOG sixteenth (11)).
"""
import csv, re, sys
name, jobs = sys.argv[1], sys.argv[2:]
last = {}
for r in csv.DictReader(open('work/twins/results.csv')):
    last[r['addr'].lower()] = r
left = [r for r in last.values() if r['job'] in jobs and r['verdict'] != 'SAME-SHAPE']
out = []
for job in jobs:
    text = open(f'work/twins/jobs/{job}.md').read()
    secs = re.split(r'(?m)^(?=## target )', text)[1:]
    for s in secs:
        a = re.match(r'## target (0x[0-9a-fA-F]+)', s).group(1).lower()
        r = last.get(a)
        if r and r in left:
            out.append(f"Earlier: {job}, {r['verdict']}, {r['tries']} tries, {r['similarity']}%, name {r['guessed_name']}\n" + s.rstrip() + '\n')
head = f"""# Twin job {name}: {len(out)} leftovers of the haiku jobs {', '.join(jobs)} (sonnet pass)

Goal and rules as in any twin job (your agent instructions). Write `work/twins/{name}/code/{name}.cpp` and test with
`.venv/bin/python -I scripts/try_func.py work/twins/{name}/code/{name}.cpp SYMBOL-SUBSTRING 0xADDR SIZE`.
Each target was tried by a cheaper agent: its best attempt is in `work/twins/<job>/code/<job>.cpp` (search for the guessed name);
start from it. The decompilation can be wrong (float code shown as an empty stub or a thunk): when the DIFF shows code the
decompilation lacks, read the retail code with `.venv/bin/python -I scripts/retdis.py 0xADDR SIZE` and write from that.
If a DIFF remains only at the very end, retry with a size up to 12 B larger (float constants after ret).
Append results with job `{name}` to work/twins/results.csv. At most 4 tries per target.

"""
open(f'work/twins/jobs/{name}.md', 'w').write(head + '\n'.join(out))
print(f'{name}: {len(out)} targets of {len(left)} leftovers -> work/twins/jobs/{name}.md')
