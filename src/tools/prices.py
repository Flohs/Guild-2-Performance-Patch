"""prices.py <pid> <seconds> [on=15] [shadow=0] [sweep=0]: sets the switches of the price part, lets the game run, prints counters and differences"""
import sys,struct,time; from g2dll import *
class Q(P):
    def pw(s,o,v): assert k.WriteProcessMemory(s.h,s.PR+o,struct.pack('<i',v),4,None)
    def get(s):
        b=s.rd(s.PR,152+13*4+256+68); N='nA nB nC nF nCmp nHit badA badB badC badF badD cmpA cmpB cmpC cmpF cmpD'.split(); d=dict(zip(N,struct.unpack_from('<16I',b,16)))
        d.update(zip('tA tC tF oA oC oF fA fC fF'.split(),struct.unpack_from('<9Q',b,80))); d.update(zip('sweep sweepDone nMk maxSlots maxPeople'.split(),struct.unpack_from('<5i',b,152)))
        d['first']=struct.unpack_from('<8i',b,172); d['hN']=struct.unpack_from('<16I',b,152+52+256); d['other']=struct.unpack_from('<I',b,152+52+256+64)[0]; d['patched']=s.u(s.PR+12); return d
if __name__=='__main__':
    p=Q(int(sys.argv[1])); a=[int(x) for x in sys.argv[2:]]+[15,0,0][len(sys.argv)-3:]; p.pw(4,a[1]); p.pw(8,a[2]); x=p.get(); st=p.head()['nFinder']; time.sleep(a[0])
    if a[3]:
        p.pw(152,1); t=time.time()
        while p.get()['sweepDone']==x['sweepDone'] and time.time()-t<60: time.sleep(.1)
    y=p.get(); s=max(1,p.head()['nFinder']-st); D=lambda n:y[n]-x[n]; us=lambda n:D(n)/3.6e6/s
    print(f"patched {y['patched']}, {s} steps; per step: price {D('nA')/s:.1f} calls, demand {D('nB')/s:.1f}, people {D('nC')/s:.1f}, stock {D('nF')/s:.1f}, comparisons {D('nCmp')/s:.1f}, from memory {D('nHit')/s:.1f}")
    print(f"ms per step: price {us('tA'):.3f}, people elsewhere {us('tC'):.3f}, stock elsewhere {us('tF'):.3f}; markets {y['nMk']}, most slots {y['maxSlots']}, most people {y['maxPeople']}, other thread {D('other')}, pieces asked (1,2-3,4-7,...) {[b-c for b,c in zip(y['hN'],x['hN'])][1:9]}")
    if a[2]: print('checked/different:',*(f"{n} {D('cmp'+c)}/{D('bad'+c)}" for n,c in zip(('price','demand','people','stock','sweep'),'ABCFD')),'| old/new ms per step:',*(f"{n} {us('o'+c):.3f}/{us('f'+c):.3f}" for n,c in zip(('price','people','stock'),'ACF')),'| first',y['first'] if y['first'][0] else '-')
    elif a[3]: print('sweep checked/different:',D('cmpD'),D('badD'),y['first'] if y['first'][0] else '')
