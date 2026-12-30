"""bench.py <pid> <n> <rep>: replay the last n recorded real path requests with old and new code, compare paths and time"""
import sys,time; from g2dll import *
p=P(int(sys.argv[1])); h=p.head(); n=min(int(sys.argv[2]),h['nReq'],8192); d=h['benchDone']; print({k:v for k,v in h.items() if k not in('hist','histSteps')})
A,B=(int(x) for x in (sys.argv[4] if len(sys.argv)>4 else '03')); p.wr(64,int(sys.argv[3])|A<<8|B<<10); p.wr(56,n); t=time.time()
while p.head()['benchDone']==d and time.time()-t<100: time.sleep(.2)
h=p.head(); print(f'{n} requests, bench took {time.time()-t:.1f} s, different results: {h["mismatch"]}, tables left {h["tables"]}, weird {h["weird"]}')
R=p.res(n); G=3.6e3; import collections
c=collections.Counter(r[1][0] for r in R); print('result codes',dict(c))
def line(nm,L):
    if not L: return
    o=sum(r[1][4] for r in L); w=sum(r[2][4] for r in L); st=sum(r[1][1] for r in L); print(f'{nm:34} {len(L):5} searches, {st/len(L):7.1f} steps each | old {o/G/len(L):8.1f} us, new {w/G/len(L):8.1f} us, {o/max(w,1):5.2f}x | share of old time {100*o/tot:4.1f} % | per step old {o/G*1000/max(st,1):6.0f} ns, new {w/G*1000/max(st,1):6.0f} ns')
tot=sum(r[1][4] for r in R)
line('all',R)
for a in sorted(c): line(f'result {a}',[r for r in R if r[1][0]==a])
for nm,L in(('town map (4)',[r for r in R if r[0][0]==4]),('houses',[r for r in R if r[0][0]!=4])):
    line(nm,L)
    if L: print(f'   coarse route: old {sum(r[1][5] for r in L)/G/len(L):.1f} us, new {sum(r[2][5] for r in L)/G/len(L):.1f} us, links looked at {sum(r[1][6] for r in L)/len(L):.0f}, nodes {sum(r[1][7] for r in L)/len(L):.0f}')
bad=[r for r in R if r[1][:4]!=r[2][:4]]; print(len(bad),'differences, on the town map',sum(r[0][0]==4 for r in bad),'; same steps of coarse route in',sum(r[1][6:8]==r[2][6:8] for r in bad)); [print('  ',r[0],r[1][:4]+r[1][6:],r[2][:4]+r[2][6:]) for r in bad[:5]]
import pickle; pickle.dump(R,open('bench.pickle','wb'))
