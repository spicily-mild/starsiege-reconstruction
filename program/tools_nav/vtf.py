"""vtf.py SYM ADDR FUNCSTART < variants: reads blocks `@@ label` + replacement FULL function text on stdin (the current function text is block 'old'
taken from navigation.cpp: the text from the line starting FUNCSTART to the first line that is exactly `}`), runs vt.py and prints the lines."""
import re, subprocess, sys, tempfile
R = '/home/olli/claude/transfer/linux_kit/starsiege'
sym, addr, start = sys.argv[1:4]
src = open(R + '/recon/program/code/navigation.cpp').read()
i = src.index(start)
j = src.index('\n}\n', i) + 3
cur = src[i:j].rstrip('\n')
blocks = re.split(r'^@@ ?(.*)\n', sys.stdin.read(), flags=re.M)[1:]
out = '@@ old\n' + cur + '\n'
for k in range(0, len(blocks), 2):
    out += '@@ %s\n%s\n' % (blocks[k].strip(), blocks[k + 1].rstrip('\n'))
f = tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False, dir='/tmp/claude-1000/-home-olli-claude-transfer-linux-kit-starsiege/1c3dcdd8-e8a5-4697-8f5e-dbf1942a56a2/scratchpad')
f.write(out); f.close()
sys.stdout.write(subprocess.run(['python3', R + '/recon/program/tools_nav/vt.py', sym, addr, f.name] + sys.argv[4:], capture_output=True, text=True).stdout)
