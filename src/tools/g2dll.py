"""Access to the exported blocks of the DLL (loaded as sentry.dll) in a running test copy of the game. Only programs named G2Perf*.exe are accepted."""
import ctypes as C,struct,sys,time
from ctypes import wintypes as W
k=C.WinDLL('kernel32'); ps=C.WinDLL('psapi'); k.OpenProcess.restype=W.HANDLE
for n in('ReadProcessMemory','WriteProcessMemory'): getattr(k,n).argtypes=[W.HANDLE,C.c_void_p,C.c_void_p,C.c_size_t,C.c_void_p]
class P:
    def __init__(s,pid):
        s.h=k.OpenProcess(0x0438|0x1000,False,pid); b=C.create_unicode_buffer(600); n=W.DWORD(600); k.QueryFullProcessImageNameW(W.HANDLE(s.h),0,b,C.byref(n)); assert 'G2Perf' in b.value,b.value
        MA=(W.HMODULE*600)(); need=W.DWORD(); ps.EnumProcessModulesEx(W.HANDLE(s.h),MA,C.sizeof(MA),C.byref(need),1); s.S=None
        for m in MA[:need.value//C.sizeof(W.HMODULE)]:
            nm=C.create_unicode_buffer(300); ps.GetModuleFileNameExW(W.HANDLE(s.h),W.HMODULE(m),nm,300)
            if nm.value.lower().endswith('sentry.dll'):
                e=s.u(m+s.u(m+0x3c)+24+96); f=s.u(m+e+28); B={s.u(x):x for x in(m+s.u(m+f+4*i) for i in range(s.u(m+e+20)))}; s.S=B.get(0x47325054); s.TR=B.get(0x54524143); s.PR=B.get(0x52504732); s.SC=B.get(0x52435332)
        assert s.S and s.u(s.S)==0x47325054,'my DLL is not loaded'
    def rd(s,a,n): q=C.create_string_buffer(n); assert k.ReadProcessMemory(s.h,a,q,n,None); return q.raw
    def u(s,a): return struct.unpack('<I',s.rd(a,4))[0]
    def wr(s,o,*v): x=struct.pack(f'<{len(v)}i',*v); assert k.WriteProcessMemory(s.h,s.S+o,x,len(x),None)
    def head(s):
        b=s.rd(s.S,72+128*4+48*4); m,on,pt,mine,orig,tb,weird,finds,tF,tf,nF,nR,bN,bD,bR,mis=struct.unpack_from('<IiIIIIIIQQIIiiiI',b); a=struct.unpack_from('<176I',b,72)
        return dict(on=on,patched=pt,mine=mine,orig=orig,tables=tb,weird=weird,finds=finds,tFinder=tF,tFind=tf,nFinder=nF,nReq=nR,benchN=bN,benchDone=bD,mismatch=mis,codes={i:x for i,x in enumerate(a[:128]) if x},hist=a[128:152],histSteps=a[152:176])
    def res(s,n):
        R=s.S+72+176*4; q=s.rd(R,24*n); o=s.rd(R+24*8192,40*n); w=s.rd(R+64*8192,40*n)
        return [(struct.unpack_from('<6i',q,24*i),struct.unpack_from('<iiiIQQii',o,40*i),struct.unpack_from('<iiiIQQii',w,40*i)) for i in range(n)]
