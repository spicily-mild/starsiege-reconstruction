import sys,re
sys.path.insert(0,'/home/olli/claude/transfer/linux_kit/starsiege/scripts')
import obj_data
n,b=obj_data.segment_bytes(sys.argv[1],'_DATA')
for m in re.finditer(rb'[\x20-\x7e]{3,}',b): print(m.start(), m.group()[:30])
print('len',len(b))
