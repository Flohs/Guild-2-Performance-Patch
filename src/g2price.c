// g2price: faster market prices, stock counts and people counts for The Guild 2 (part of g2path.c). Same arithmetic, same results.
// Original: 0x7c77a0 price of n pieces, 0x7c73a0 demand, 0x781610 people of a town, 0x7cd7b0 stock of one item, 0x7f11e0 comparison of one shop with one market
typedef struct RB{u8 col,p[3];struct RB*up,*l,*r;u32 key;void*val;}RB;    // node of the program's maps (STLport)
typedef struct Slot{int id,n;u8 keep;}Slot;
#define I(p,o) (*(int*)((u8*)(p)+(o)))
#define FL(p,o) (*(float*)((u8*)(p)+(o)))
#define PT(p,o) (*(void**)((u8*)(p)+(o)))
typedef struct Pr{u32 magic;int on,shadow,patched;                        // 0   on: 1 stock, 2 people, 4 price, 8 remember within one comparison
  u32 nA,nB,nC,nF,nCmp,nHit;                                             // 16  calls: price, demand, people, stock, comparisons, demand taken from memory
  u32 badA,badB,badC,badF,badD,cmpA,cmpB,cmpC,cmpF,cmpD;                  // 40  shadow: differences and number of checks (D: the sweep over all markets)
  u64 tA,tC,tF,oA,oC,oF,fA,fC,fF;                                        // 80  clock ticks: all calls from outside; shadow: old, new
  int sweep,sweepDone,nMk,maxSlots,maxPeople,first[8];void*mk[64];        // 152
  u32 hN[16],nOther;}Pr;                                                  // nOther: calls from another thread, left to the original
__declspec(dllexport) volatile Pr PR={0x52504732,15};

typedef int(THIS*FA)(void*,int,u8*,int);typedef ld(THIS*FB)(void*,int,u8*);typedef int(THIS*FC)(void*);typedef int(THIS*FF)(void*,int,int*,int*);typedef int(THIS*FCmp)(void*,int,int,int,int,int,int);
void*aA=(void*)0x7c77a6,*aB=(void*)0x7c73a7,*aC=(void*)0x781616,*aF=(void*)0x7cd7b5,*aCmp=(void*)0x7f11e6;
extern int THIS tA(void*,int,u8*,int)__asm__("tA");extern ld THIS tB(void*,int,u8*)__asm__("tB");extern int THIS tC(void*)__asm__("tC");extern int THIS tF(void*,int,int*,int*)__asm__("tF");extern int THIS tCmp(void*,int,int,int,int,int,int)__asm__("tCmp");
__asm__(".globl tA\ntA:\n flds 0xae0d30\n jmp *_aA\n"
 ".globl tB\ntB:\n sub $8,%esp\n mov 16(%esp),%edx\n jmp *_aB\n"
 ".globl tC\ntC:\n push %ebx\n push %ebp\n push %esi\n push %edi\n mov %ecx,%edi\n jmp *_aC\n"
 ".globl tF\ntF:\n mov 8(%esp),%eax\n push %ebx\n jmp *_aF\n"
 ".globl tCmp\ntCmp:\n push %ebp\n mov %esp,%ebp\n and $-8,%esp\n jmp *_aCmp\n");
#define pItem FN(u8*(*)(int),0x7076e0)
static int raw,depth;static u32 gen=1,alt,simT;    // raw: the original is running, leave all its inner calls alone; simT: thread of the simulation, 0 until its first step
static inline u32 thr(void){u32 t;__asm__("movl %%fs:0x24,%0":"=r"(t));return t;}
#define ALIEN (thr()!=simT&&(PR.nOther++,1))
static inline void touch(const void*p){__asm__ volatile("prefetcht0 (%0)"::"r"(p));}
static inline int cut(ld v){long long i;__asm__("fistpll %0":"=m"(i):"t"(v):"st");ld d=v-(ld)i;if(v>=0){if(d<0)i--;}else if(d>0)i++;return (int)i;} // the program's cast to a whole number

// ---- stock of one item: one walk over the used slots instead of one search per slot number
static RB*nx(RB*x){if(x->r){x=x->r;while(x->l)x=x->l;return x;}RB*y=x->up;while(x==y->r){x=y;y=y->up;}return x->r!=y?y:x;}
static int stock(void*s,int id,int*cnt,int*empty){
  if(cnt)*cnt=0;if(empty)*empty=0;int n=I(s,0x6c),sum=0;if(n<=0)return 0;RB*root=PT(s,0x48);
  int(*cb)(int,void*)=PT(s,0x78);if(n>PR.maxSlots)PR.maxSlots=n;
  if(!cb&&!empty){RB*st[64];int k=0;for(RB*x=root;x;){if(x->key<(u32)n){Slot*q=x->val;if(q&&q->id==id){sum+=q->n;if(cnt)++*cnt;}if(x->r)st[k++]=x->r;}x=x->l?x->l:k?st[--k]:0;}return sum;}
  void*def=cb?pItem(id):0;RB*hd=(RB*)((u8*)s+0x44),*x=root?hd->l:hd;
  for(u32 i=0;(int)i<I(s,0x6c);i++){if(cb&&!(cb(i,def)&255))continue;
    while(x!=hd&&x->key<i)x=nx(x);Slot*q=x!=hd&&x->key==i?x->val:0;
    if(q){if(q->id==id){sum+=q->n;if(cnt)++*cnt;continue;}if(q->keep||q->n)continue;}if(empty)++*empty;}
  return sum;}

// ---- people of a town that have none of the states in the mask at 0xc0dde0
static struct{void**vt;int sim;}cls[64];
static int isSim(void**p){void**vt=p[0];u32 h=((u32)vt>>2)*2654435761u>>26;if(cls[h].vt==vt)return cls[h].sim;
  const u8*f=vt[6];int fix=f[0]==0xb8&&f[5]==0xc3;void*c=((void*(THIS*)(void*))vt[6])(p);int r=0;while(c){if(c==(void*)0xd0ce9c){r=1;break;}c=PT(c,8);}
  if(fix){cls[h].vt=vt;cls[h].sim=r;}return r;}
static int people(void*t){void*l=PT(t,0x3c8);if(!l)return tC(t);
  void***b=PT(l,0x30),***e=PT(l,0x34);int n=(int)(e-b),r=0;const u32*M=(const u32*)0xc0dde0;u32 m0=M[0],m1=M[1],m2=M[2],m3=M[3],any=m0|m1|m2|m3;if(n>PR.maxPeople)PR.maxPeople=n;
  for(int i=0;i<n;i++){if(i+6<n){u8*q=(u8*)b[i+6];touch(q);touch(q+0x144);touch(q+0x16c);}
    void**p=b[i];if(!p||!isSim(p))continue;
    if(!any||(I(p,0x144)&&!((u32)I(p,0x160)&m0)&&!((u32)I(p,0x164)&m1)&&!((u32)I(p,0x168)&m2)&&!((u32)I(p,0x16c)&m3)))r++;}
  return r;}

// ---- values that cannot change while one shop is compared with one market
static struct{u32 g;void*t;int v;}mP;static struct{u32 g;void*m;int id;u8*r;ld v;}mB;static struct{u32 g;void*s;int id,v;}mS;
#define MEMO (depth&&(PR.on&8))
static int peopleM(void*t){if(!(PR.on&2))return tC(t);if(!MEMO)return people(t);if(mP.g!=gen||mP.t!=t){mP.v=people(t);mP.t=t;mP.g=gen;}return mP.v;}
static int stockM(void*s,int id){if(!(PR.on&1))return tF(s,id,0,0);if(!MEMO)return stock(s,id,0,0);if(mS.g!=gen||mS.s!=s||mS.id!=id){mS.v=stock(s,id,0,0);mS.s=s;mS.id=id;mS.g=gen;}return mS.v;}

static ld demand(void*m,int id,u8*r){void**vt=PT(m,0);
  const float*b=PT(r,0x10),*e=PT(r,0x14);int c=((int)((const u8*)e-(const u8*)b)>>4)-288;ld s=0;for(const float*p=b+4*(c>0?c:0);p!=e;p+=4)s+=*p;
  if(c<0)s-=(ld)c*FL(r,0x20)*F(0xb3b688);
  float v=(float)s,half=(float)((ld)FL(r,0x20)*F(0xae1e78)),lim=F(0xae1e74)<half?half:3.0f,base=s>(ld)lim?v:lim;
  int lo=I(r,0x60),hi;if(lo==-1){u8*d=pItem(id);if(!d)return base;lo=*(short*)(d+0x12);hi=*(short*)(d+0x14);}else hi=I(r,0x64);
  if(hi<=0)return base;
  void*t=((void*(THIS*)(void*))vt[0x63])(m);int lv=I(t,0x394)-1;
  ld f=(ld)(hi-lo)*(ld)lv*F(0xae2300)+(ld)lo,g=(ld)(lv>0?lv:0)*F(0xae33e4)+F(0xae1e7c);if(g>F(0xae64fc))g=f; // the program really takes f here
  float h=(float)(g+f);ld p=(ld)(t?peopleM(t):0)*F(0xae1948);if(p<F(0xae1e7c))p=F(0xae1e7c);else if(p>F(0xae22bc))p=F(0xae22bc);
  p*=h;return base<p?p:(ld)base;}

static struct{int D,S,neg,n,sum;float k,a,b;}mX;  // price of the first n pieces: depends on nothing but these values
static int price(void*m,int id,u8*r,int n){float a=FL(r,0x2c),b=FL(r,0x38);
  if(a==0&&b==0)return cut(FL(r,0x1c))*n;
  void*s=((void*(THIS*)(void*,int))((void**)PT(m,0))[0x69])(m,0);int S=s?stockM(s,id):0;ld dv;
  if(MEMO){if(mB.g!=gen||mB.m!=m||mB.id!=id||mB.r!=r){mB.v=demand(m,id,r);mB.m=m;mB.id=id;mB.r=r;mB.g=gen;}else PR.nHit++;dv=mB.v;}else dv=demand(m,id,r);
  int D=cut(dv),neg=n<0;if(neg)n=-n;if(n<=0)return 0;
  float k;switch(I(r,0x28)){case 1:case 8:k=20;break;case 3:k=10;break;case 4:case 5:k=8;break;default:k=1;}
  int i=0,sum=0;if((PR.on&8)&&mX.n&&mX.n<=n&&mX.D==D&&mX.S==S&&mX.neg==neg&&mX.k==k&&mX.a==a&&mX.b==b){i=mX.n;sum=mX.sum;}
  ld up_=(ld)D+k,dn=(ld)S+k;
  for(;i<n;i++){ld x=(up_/(neg?dn-(ld)i:dn+(ld)i)-F(0xae1e7c))*F(0xae1e78);if(x>1)x=1;else if(x<-1)x=-1;int v=cut((x+F(0xae1e7c))*a+b);sum+=v>1?v:1;}
  mX.D=D;mX.S=S;mX.neg=neg;mX.n=n;mX.sum=sum;mX.k=k;mX.a=a;mX.b=b;return sum;}

// ---- entries. shadow: both ways on every real call, in turns which one goes first
static int busy; // inside one of my entries: do not count inner calls twice
static void bad(int kind,int a,int b,int c,int o,int n){if(!PR.first[0]){PR.first[1]=kind;PR.first[2]=a;PR.first[3]=b;PR.first[4]=c;PR.first[5]=o;PR.first[6]=n;PR.first[0]=1;}}
#define BOTH(OLD,NEW,to,tn) {u64 q0,q1,q2;if(++alt&1){q0=tsc();raw=1;o=OLD;raw=0;q1=tsc();n_=NEW;q2=tsc();PR.to+=q1-q0;PR.tn+=q2-q1;}else{q0=tsc();n_=NEW;q1=tsc();raw=1;o=OLD;raw=0;q2=tsc();PR.tn+=q1-q0;PR.to+=q2-q1;}}
int THIS myA(void*m,int id,u8*r,int n){if(ALIEN||raw)return tA(m,id,r,n);PR.nA++;PR.hN[lg((n<0?-n:n)+1)&15]++;
  {int i=0;while(i<PR.nMk&&PR.mk[i]!=m)i++;if(i==PR.nMk&&i<64){if(!i)PR.first[7]=I(m,0);PR.mk[i]=m;PR.nMk++;}}
  if(PR.shadow){int o,n_;busy++;BOTH(tA(m,id,r,n),price(m,id,r,n),oA,fA)busy--;PR.cmpA++;if(o!=n_){PR.badA++;bad(1,(int)m,id,n,o,n_);}return o;}
  u64 t=tsc();busy++;int x=PR.on&4?price(m,id,r,n):tA(m,id,r,n);busy--;PR.tA+=tsc()-t;return x;}
ld THIS myB(void*m,int id,u8*r){if(ALIEN||raw)return tB(m,id,r);PR.nB++;if(!(PR.on&4))return tB(m,id,r);
  if(PR.shadow){raw=1;ld o=tB(m,id,r);raw=0;busy++;ld n=demand(m,id,r);busy--;PR.cmpB++;if(!(o==n)){PR.badB++;bad(2,(int)m,id,0,cut(o*1000),cut(n*1000));}return o;}return demand(m,id,r);}
int THIS myC(void*t){if(ALIEN||raw)return tC(t);PR.nC++;if(PR.shadow&&!busy){int o,n_;BOTH(tC(t),people(t),oC,fC)PR.cmpC++;if(o!=n_){PR.badC++;bad(3,(int)t,0,0,o,n_);}return o;}
  if(!(PR.on&2))return tC(t);if(busy)return people(t);u64 q=tsc();int x=people(t);PR.tC+=tsc()-q;return x;}
int THIS myF(void*s,int id,int*c,int*e){if(ALIEN||raw)return tF(s,id,c,e);PR.nF++;
  if(PR.shadow&&!busy){int o,n_,c1,e1,c2,e2;BOTH(tF(s,id,c?&c1:0,e?&e1:0),stock(s,id,c?&c2:0,e?&e2:0),oF,fF)PR.cmpF++;if(o!=n_||(c&&c1!=c2)||(e&&e1!=e2)){PR.badF++;bad(4,(int)s,id,c&&c1!=c2?c1:e?e1:0,o,n_);}if(c)*c=c1;if(e)*e=e1;return o;}
  if(!(PR.on&1))return tF(s,id,c,e);if(busy)return stock(s,id,c,e);u64 q=tsc();int x=stock(s,id,c,e);PR.tF+=tsc()-q;return x;}
int THIS myCmp(void*t,int a,int b,int c,int d,int e,int f){if(ALIEN)return tCmp(t,a,b,c,d,e,f);PR.nCmp++;depth++;gen++;int r=tCmp(t,a,b,c,d,e,f);depth--;gen++;return r;}

// ---- every item of every market, buying and selling: what the trade window asks for
static void sweep(void){static const short N[]={1,2,3,5,8,10,13,20,37,50,75,100};
  for(int i=0;i<PR.nMk;i++){void*m=PR.mk[i];if((u32)PT(m,0)!=PR.first[7])continue;RB*hd=(RB*)((u8*)m+0x380);if(!hd->up)continue;int g=0;
    for(RB*x=hd->l;x!=hd&&g++<4000;x=nx(x),gen++)for(int k=0;k<48;k++){int n=N[k%12],sell=k/12&1;
      raw=1;int o=FN(int(THIS*)(void*,int,int,int),0x7c7ef0)(m,x->key,n,sell);raw=0;if(k>=24)depth=1;int w=FN(int(THIS*)(void*,int,int,int),0x7c7ef0)(m,x->key,n,sell);depth=0;
      PR.cmpD++;if(o!=w){PR.badD++;bad(5,(int)m,x->key,sell?n:-n,o,w);}}}}
static void priceStep(void){simT=thr();depth=0;gen++;if(PR.sweep){busy++;sweep();busy--;PR.sweep=0;PR.sweepDone++;}}

static void pricePatch(int(STD*prot)(void*,u32,u32,u32*)){
  static const struct{u32 at;const char*b;int n;void*to;}Q[]={{0x7c77a0,"\xd9\x05\x30\x0d\xae\x00\x83\xec\x08",9,myA},{0x7c73a0,"\x83\xec\x08\x8b\x54\x24\x10\xd9\x05",9,myB},{0x781610,"\x53\x55\x56\x57\x8b\xf9\xe8\x55",8,myC},
    {0x7cd7b0,"\x8b\x44\x24\x08\x53\x55\x56\x33\xed",9,myF},{0x7f11e0,"\x55\x8b\xec\x83\xe4\xf8\x6a\xff\x68\xd1\xa0\xaa",12,myCmp}};
  for(int i=0;i<5;i++)if(!same((u8*)Q[i].at,(const u8*)Q[i].b,Q[i].n))return;
  if(!same((u8*)0x789760,(const u8*)"\xb8\x9c\xce\xd0\x00\xc3",6))return;
  u32 o,o2;if(!prot((void*)0x781000,0x71000,0x40,&o))return;for(int i=0;i<5;i++)jmp(Q[i].at,Q[i].to);prot((void*)0x781000,0x71000,o,&o2);PR.patched=1;}
