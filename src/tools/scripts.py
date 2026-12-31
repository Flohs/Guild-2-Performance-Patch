"""scripts.py <pid>: did the DLL repair the script Library/f.lua while the game read it from the disk?"""
import sys,struct
from g2dll import P
p=P(int(sys.argv[1])); m,on,lines,fixed=struct.unpack('<IIII',p.rd(p.SC,16))
print(f'active: {on}, script lines read: {lines}, repaired: {fixed}')
