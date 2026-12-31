// g2path: faster search step for The Guild 2 (GuildII.exe 5.23, always loaded at 0x400000). Same order, same arithmetic, same paths.
typedef unsigned char u8; typedef unsigned int u32; typedef unsigned long long u64; typedef long double ld;
#define THIS __attribute__((thiscall))
#define STD __attribute__((stdcall))
int _fltused=1;
void*memset(void*d,int v,u32 n){u8*p=d;while(n--)*p++=(u8)v;return d;}
void*memcpy(void*d,const void*s,u32 n){u8*p=d;const u8*q=s;while(n--)*p++=*q++;return d;}

typedef struct Node{int x,y;void*link;struct Node*parent;float cost,g,h;u8 open,p[3];float len;int heap,seq;}Node;            // 0x2c
typedef struct TN{int col;struct TN*up,*l,*r;int key;Node*val;}TN;
typedef struct Ctx{void*vt;int ref;                                   // 00
  u8*sc,*sf,*sl;void*sn;u8*fc,*ff,*fl;void*fn;void*map;int mapn;       // 08 deque of nodes, two per block
  Node**hb,**he,**hc;                                                  // 30 heap
  int tcol;TN*root,*left,*right;int count,pad50;                       // 3c tree
  int seq,maxClosed,closed;float maxCost;int sx,sy,ex,ey,gx,gy;float w7c;void*l0,*l1;int i88;float f8c;u8 high,found,run,p93;}Ctx; // 94
typedef struct Map{u8 a[0x38];int w,h;u8 b[0x10];u8*cells;u8 c[0x45];u8 ok;u8 e[0x3e];void*world;}Map;
typedef struct Grid{void**vt;int ref;void*pl0,*pl1;int i10;Map*map;void*pat;int patId;Ctx*c20,*c24,*cur;u8 b2c,p2d[3];int i30,i34;u8 a38[12];
  int wq[8];u8 a64[8];u8 b6c,b6d,b6e,b6f;int w,h,mapId,state;void*lastTile;u8 ckOk,p85[3];void*ck;u8 b8c,p8d[3];int s90[7];u8 bac,pad[3];void*finder,*world;int tried;u8 bbc;}Grid;
_Static_assert(sizeof(Node)==0x2c,"");_Static_assert(__builtin_offsetof(Ctx,hb)==0x30,"");_Static_assert(__builtin_offsetof(Ctx,seq)==0x54,"");_Static_assert(__builtin_offsetof(Ctx,high)==0x90,"");
_Static_assert(__builtin_offsetof(Map,cells)==0x50,"");_Static_assert(__builtin_offsetof(Map,ok)==0x99,"");_Static_assert(__builtin_offsetof(Map,world)==0xd8,"");
_Static_assert(__builtin_offsetof(Grid,b2c)==0x2c,"");_Static_assert(__builtin_offsetof(Grid,wq)==0x44,"");_Static_assert(__builtin_offsetof(Grid,b6c)==0x6c,"");_Static_assert(__builtin_offsetof(Grid,lastTile)==0x80,"");
_Static_assert(__builtin_offsetof(Grid,ck)==0x88,"");_Static_assert(__builtin_offsetof(Grid,finder)==0xb0,"");_Static_assert(__builtin_offsetof(Grid,tried)==0xb8,"");_Static_assert(__builtin_offsetof(Grid,bbc)==0xbc,"");

typedef struct Req{int map,pat,sx,sy,ex,ey;}Req;
typedef struct Res{int code,steps,len;u32 hash;u64 t,tf;int hx,hc;}Res; // 40
typedef struct St{u32 magic;int on,patched;                    // 0
  u32 mine,orig,tables,weird,finds;                            // 12
  u64 tFinder,tFind;u32 nFinder,nReq;                          // 32
  int benchN,benchDone,benchRep;u32 mismatch;                  // 56
  u32 codes[128],hist[24],histSteps[24];                       // 72
  Req req[8192];Res old[8192],new_[8192];}St;
__declspec(dllexport) volatile St S={0x47325054,3};
typedef struct Tr{int x,y,seq,par;float g,h,cost,len;}Tr;typedef struct TrB{u32 magic;int which,n[2];Tr t[2][4096];}TrB;__declspec(dllexport) volatile TrB TR={0x54524143,-1};

typedef int(THIS*StepF)(Grid*);typedef void(THIS*ClearF)(Ctx*,int);typedef int(THIS*FindF)(Grid*,int*,int*);typedef void(THIS*FinderF)(void*);
#define FN(t,a) ((t)(a))
#define oCost2 FN(float(THIS*)(void*,int),0x685520)
#define oWalk1 FN(int(THIS*)(void*,int,int),0x6855c0)
#define oTerr  FN(int(THIS*)(Map*,int,int),0x6849b0)
#define oNew   FN(Node*(THIS*)(Ctx*),0x68cd10)
#define oPush  FN(void(THIS*)(Ctx*,Node*),0x68c5d0)
#define oTile  FN(void*(THIS*)(void*,int,int),0x6898c0)
#define oSame  FN(int(THIS*)(void*,int*,int*),0x68a020)
#define oCk    FN(void*(THIS*)(Grid*),0x68b860)
#define oWay   FN(u32(THIS*)(void*),0x62e5d0)
#define oGrid  FN(Grid*(THIS*)(void*,int,int),0x62f540)
#define DIR ((const int*)0xb251f0)
#define F(a) (*(const volatile float*)(a))
#define K41 (*(const volatile double*)0xb25338)

void*aStep=(void*)0x68d3d6,*aClear=(void*)0x68c9a5,*aFind=(void*)0x68de35,*aFinder=(void*)0x633986;
extern int THIS tStep(Grid*) __asm__("tStep");extern void THIS tClear(Ctx*,int) __asm__("tClear");extern int THIS tFind(Grid*,int*,int*) __asm__("tFind");extern void THIS tFinder(void*) __asm__("tFinder");
__asm__(".globl tStep\ntStep:\n push %ebp\n mov %esp,%ebp\n and $-8,%esp\n jmp *_aStep\n"
 ".globl tClear\ntClear:\n push %ebx\n push %esi\n push %edi\n mov %ecx,%edi\n jmp *_aClear\n"
 ".globl tFind\ntFind:\n push %ebx\n push %ebp\n push %esi\n mov %ecx,%esi\n jmp *_aFind\n"
 ".globl tFinder\ntFinder:\n push %ebp\n mov %esp,%ebp\n and $-8,%esp\n jmp *_aFinder\n");
static inline u64 tsc(void){return __builtin_ia32_rdtsc();}

// ---- visited cells: one small open hash per running search
typedef struct E{int key;Node*n;}E;
typedef struct T{Ctx*c;struct T*next;E*e;u32 mask,n;TN*root;int closed;}T; // root, closed: to notice a search object that was thrown away and made anew at the same address
static void*(STD*vAlloc)(void*,u32,u32,u32);
static u8*pool;static u32 poolLeft;static E*freeE[20];static T*freeT,*bucket[1024];static Ctx*lastC;static T*lastT;
static void*mem(u32 n){n=(n+63)&~63u;if(n>poolLeft){u32 s=n>0x100000?n:0x100000;pool=vAlloc(0,s,0x3000,4);poolLeft=s;if(!pool){poolLeft=0;return 0;}}void*p=pool;pool+=n;poolLeft-=n;return p;}
static int lg(u32 n){int i=0;while((1u<<i)<n)i++;return i;}
static E*newE(u32 n){int i=lg(n);E*e=freeE[i];if(e)freeE[i]=*(E**)e;else e=mem(n*8);if(e)for(u32 j=0;j<n;j++)e[j].key=-1;return e;}
static void delE(E*e,u32 n){int i=lg(n);*(E**)e=freeE[i];freeE[i]=e;}
#define BK(c) (((u32)(c)>>4)*2654435761u>>22)
#define H(k) ((u32)(k)*2654435761u>>12)
static inline T*getT(Ctx*c){if(c==lastC)return lastT;T*t=bucket[BK(c)];while(t&&t->c!=c)t=t->next;if(t){lastC=c;lastT=t;}return t;}
static void put(T*t,int key,Node*n){u32 i=H(key)&t->mask;while(t->e[i].key!=-1)i=(i+1)&t->mask;t->e[i].key=key;t->e[i].n=n;t->n++;}
static int grow(T*t){u32 o=t->mask+1;E*a=t->e,*b=newE(o*2);if(!b)return 0;t->e=b;t->mask=o*2-1;t->n=0;for(u32 i=0;i<o;i++)if(a[i].key!=-1)put(t,a[i].key,a[i].n);delE(a,o);return 1;}
static T*makeT(Ctx*c){T*t=freeT;if(t)freeT=t->next;else t=mem(sizeof(T));if(!t)return 0;t->e=newE(512);if(!t->e){t->next=freeT;freeT=t;return 0;}t->c=c;t->root=c->root;t->closed=c->closed;t->mask=511;t->n=0;u32 b=BK(c);t->next=bucket[b];bucket[b]=t;lastC=c;lastT=t;S.tables++;return t;}
static void dropT(Ctx*c){T**p=&bucket[BK(c)];while(*p&&(*p)->c!=c)p=&(*p)->next;T*t=*p;if(!t)return;*p=t->next;delE(t->e,t->mask+1);t->next=freeT;freeT=t;if(lastC==c)lastC=0;S.tables--;}
void THIS myClear(Ctx*c,int a){dropT(c);tClear(c,a);}

// ---- terrain costs as a table, read again in every simulation step
typedef struct L{void*pat;u32 stamp;float cost[256];u8 walk[2][256];}L;
static L lut[16];static u32 stamp=1;
static L*getL(void*pat){L*l=&lut[((u32)pat>>4)&15];if(l->pat==pat&&l->stamp==stamp)return l;l->pat=pat;l->stamp=stamp;
  for(int i=0;i<256;i++){l->cost[i]=oCost2(pat,i);l->walk[0][i]=(u8)oWalk1(pat,i,0);l->walk[1][i]=(u8)oWalk1(pat,i,1);}return l;}

static volatile float f0=0,f1=1;
static inline ld oct(int ax,int ay){if(ax<0)ax=-ax;if(ay<0)ay=-ay;int lo=ax<ay?ax:ay,hi=ax<ay?ay:ax;return (ld)lo*K41+(ld)hi;}
static inline int less(Node*a,Node*b){ld x=(ld)a->h+a->g,y=(ld)b->h+b->g;return x==y?a->seq<b->seq:x<y;}
static inline void up(Node**h,int i){Node*n=h[i];while(i>0){int p=(i-1)/2;Node*q=h[p];if(!less(n,q))break;h[i]=q;q->heap=i;i=p;}h[i]=n;n->heap=i;}
static inline void pop(Ctx*c){Node**h=c->hb;h[0]->heap=-1;int n=(int)(c->he-h)-1;c->he--;if(n<1)return;Node*m=h[n];int i=0;
  for(;;){int k=2*i+1;if(k>=n)break;if(k+1<n&&less(h[k+1],h[k]))k++;if(!less(h[k],m))break;h[i]=h[k];h[i]->heap=i;i=k;}h[i]=m;m->heap=i;}

// floor of the root of a whole number, as the program's fsqrt + cut off gives it
static inline int isq(int v){ld q=v;int i;__asm__("fsqrt":"+t"(q));__asm__("fistpl %0":"=m"(i):"t"(q):"st");return (u32)i*(u32)i>(u32)v?i-1:i;}
static inline ld hi_(int dx,int dy,float c){return (ld)isq(dx*dx+dy*dy)+c;}
typedef struct Rec{float len,cost;struct Nav*to;}Rec;typedef struct Nav{void**vt;int n;Rec**r;int p[4];int a,b,c,d;}Nav;
_Static_assert(__builtin_offsetof(Nav,a)==0x1c,"");
static int coarse(Grid*g,Ctx*c,T*t,Node*b){Nav*l=b->link;int N=l->n,W=g->w;
  S.mine++;pop(c);b->open=0;c->closed++;g->tried+=N;
  ld tq=hi_(b->x-c->gx,b->y-c->gy,c->w7c)+b->g;
  for(int i=1;i<=N;i++){Rec*q=l->r[i<N?i:0];Nav*to=q->to;if(!to)continue;int x,y;
    if((u32)to->vt[0]==0x688a80){x=(to->a+to->c)/2;y=(to->b+to->d)/2;}else{int p[2];((void*(THIS*)(void*,int*))to->vt[0])(to,p);x=p[0];y=p[1];}
    float len=(float)((ld)(int)q->len+b->len);int key=W*y+x;u32 h=H(key)&t->mask;Node*n=0;while(t->e[h].key!=-1){if(t->e[h].key==key){n=t->e[h].n;break;}h=(h+1)&t->mask;}
    if(n){if(tq>(ld)n->g-F(0xae2c44))continue;if(b->parent==n)continue;
      n->g=(float)tq;n->parent=b;n->len=len;if(n->open){int j=n->heap;if(j>=0&&j<(int)(c->he-c->hb))up(c->hb,j);}continue;}
    if(c->fc!=c->fl-0x2c){n=(Node*)c->fc;c->fc+=0x2c;n->open=1;n->heap=-1;n->seq=c->seq++;}else n=oNew(c);
    n->g=(float)(hi_(b->x-x,b->y-y,b->cost)+b->g);n->parent=b;n->link=to;n->x=x;n->y=y;n->cost=q->cost;n->len=len;n->h=(float)hi_(x-c->gx,y-c->gy,q->cost);
    put(t,key,n);if(c->he==c->hc)oPush(c,n);else{int j=(int)(c->he-c->hb);*c->he++=n;n->heap=j;up(c->hb,j);}
  }
  return 2;}

static int viaOrig(Grid*g){Ctx*c=g->cur;int run=c&&c->run&&!c->high;S.orig++;int n=c?c->closed:0;int r=tStep(g);
  if(run&&(r!=2||g->cur!=c||!c->run)){S.codes[r&127]++;int b=lg(n+1);S.hist[b]++;S.histSteps[b]+=n;}return r;}

int THIS myStep(Grid*g){
  Ctx*c=g->cur;
  if(TR.which>=0&&c&&c->hb!=c->he&&!c->high){int w=TR.which,j=TR.n[w];if(j<4096){Node*q=c->hb[0];volatile Tr*z=&TR.t[w][j];z->x=q->x;z->y=q->y;z->seq=q->seq;z->par=q->parent?q->parent->seq:-1;z->g=q->g;z->h=q->h;z->cost=q->cost;z->len=(float)c->w7c;TR.n[w]=j+1;}}
  if(!g->b6d||!g->b2c||!c||g->state!=1||g->b6f||c->hb==c->he)return viaOrig(g);
  T*t=getT(c);if(t&&(t->closed!=c->closed||t->root!=c->root)){S.codes[126]++;dropT(c);t=0;}if(!t&&!(S.on&(c->high?2:1)))return viaOrig(g);
  Node*b=c->hb[0];Nav*nl=b->link;
  if(!c->high!=!nl||(nl&&((u32)nl->vt[1]!=0x8f7990||(u32)nl->vt[2]!=0x685400||nl->n<=0))){S.weird++;if(t)S.codes[127]++;return viaOrig(g);}
  if(c->closed+1>c->maxClosed)return viaOrig(g);
  if(c->maxCost>F(0xb20148)&&(ld)b->h+b->g>(ld)c->maxCost)return viaOrig(g);
  if(b->x==c->gx&&b->y==c->gy)return viaOrig(g);
  if((b->x>>4)==(c->ex>>4)&&(b->y>>4)==(c->ey>>4)&&oWay(g->wq)>1){void*k=oCk(g);if(k){void*q=oTile(k,b->x,b->y);if(q&&q!=g->lastTile&&(oSame(q,&b->x,&c->ex)&255))return viaOrig(g);}}
  if(!t){if(c->count!=1||!c->root)return viaOrig(g);t=makeT(c);if(!t)return viaOrig(g);put(t,c->root->key,c->root->val);}
  while((t->n+(nl?nl->n:8))*2>t->mask)if(!grow(t))return viaOrig(g);
  t->closed++;if(nl)return coarse(g,c,t,b);
  S.mine++;
  pop(c);b->open=0;c->closed++;g->tried+=8;
  L*l=getL(g->pat);const u8*walk=l->walk[g->bbc==0];Map*m=g->map;int W=g->w,HH=g->h;const u8*cells=(m->ok&&!m->world)?m->cells:0;
  // the way to a neighbour costs 1 or 1.41 times the cost of the cell we stand on; same operations as the program, in its rounding mode
  ld ds=(ld)f0*K41+(ld)f1,dd=(ld)f1*K41+(ld)f1; // really multiply: the game's FPU mode rounds here
 float w=b->cost;if(w>F(0xb20148)){ds*=w;dd*=w;}
  ld ts=ds+b->g,td=dd+b->g;ld eps=F(0xae2c44);
  // copied from the program: for a cell already visited it takes the distance from here to the goal, not the step to that cell
  ld tq=oct(b->x-c->gx,b->y-c->gy);if(c->w7c>F(0xb20148))tq*=c->w7c;tq+=b->g;
  float len=(float)((ld)1+b->len);
  for(int i=1;i<=8;i++){
    int k=i&7,dx=DIR[2*k],dy=DIR[2*k+1],x=b->x+dx,y=b->y+dy;int in=x>=0&&y>=0&&x<W&&y<HH;u8 ty=0;
    if(in)ty=cells?cells[m->w*y+x]:(u8)oTerr(m,x,y);
    if(!(x==c->ex&&y==c->ey)&&!(in&&walk[ty]))continue;
    int key=W*y+x;ld nt=(dx&&dy)?td:ts;
    u32 h=H(key)&t->mask;Node*n=0;while(t->e[h].key!=-1){if(t->e[h].key==key){n=t->e[h].n;break;}h=(h+1)&t->mask;}
    if(n){if(tq>(ld)n->g-eps)continue;if(b->parent==n)continue;
      n->g=(float)tq;n->parent=b;n->len=len;if(n->open){int j=n->heap;if(j>=0&&j<(int)(c->he-c->hb))up(c->hb,j);}continue;}
    if(c->fc!=c->fl-0x2c){n=(Node*)c->fc;c->fc+=0x2c;n->link=0;n->open=1;n->heap=-1;n->seq=c->seq++;}else n=oNew(c);
    n->parent=b;n->g=(float)nt;n->x=x;n->y=y;n->cost=l->cost[ty];n->len=len;
    {ld o=oct(x-c->gx,y-c->gy);if(n->cost>F(0xb20148))o*=n->cost;n->h=(float)o;}
    put(t,key,n);
    if(c->he==c->hc)oPush(c,n);else{int j=(int)(c->he-c->hb);*c->he++=n;n->heap=j;up(c->hb,j);}
  }
  return 2;}

static u64 lastF;static int inBench,inF; // inF: inside the finder's own step, its time is counted there

int THIS myFind(Grid*g,int*a,int*b){if(inBench)return tFind(g,a,b);volatile Req*r=&S.req[S.nReq++&8191];r->map=g->mapId;r->pat=g->patId;r->sx=a[0];r->sy=a[1];r->ex=b[0];r->ey=b[1];
  S.finds++;u64 t=tsc();if(!inF&&t-lastF>3600000000ull)stamp++; // while a game is loading no step refreshes the cost tables
  int x=tFind(g,a,b);if(!inF)S.tFind+=tsc()-t;return x;}
static void one(void*finder,volatile Req*q,volatile Res*r,int on){
  S.on=on;if(S.benchN==1){TR.which=on!=0;TR.n[on!=0]=0;}int a[2]={q->sx,q->sy},b[2]={q->ex,q->ey};Grid*g=oGrid(finder,q->map,q->pat);if(!g){r->code=-1;return;}
  g->tried=0;u64 t=tsc();int c=tFind(g,a,b),n=0;u64 tf=tsc()-t;r->hx=g->tried;r->hc=g->c20?g->c20->closed:0;if(c<100){do{c=myStep(g);n++;}while(c==2&&n<400000);}t=tsc()-t;
  u32 h=2166136261u;int len=0;for(void**p=*(void***)&g->pl0;p!=(void**)&g->pl0;p=(void**)p[0]){h=(h^(u32)p[2])*16777619u;h=(h^(u32)p[3])*16777619u;len++;}
  if(!r->steps||t<r->t)r->t=t;if(!r->steps||tf<r->tf)r->tf=tf;r->code=c;r->steps=n;r->len=len;r->hash=h;((void(THIS*)(Grid*,int))g->vt[0])(g,1);TR.which=-1;}
static void priceStep(void);
void THIS myFinder(void*f){stamp++;priceStep();
  if(S.benchN){int o=S.on,n=S.benchN;inBench=1;int A=S.benchRep>>8&3,B=S.benchRep>>10&3;memset((void*)S.old,0,n*40);memset((void*)S.new_,0,n*40);for(int k=0;k<(S.benchRep&255);k++)for(int i=0;i<n;i++){if((i+k)&1){one(f,&S.req[i],&S.old[i],A);one(f,&S.req[i],&S.new_[i],B);}else{one(f,&S.req[i],&S.new_[i],B);one(f,&S.req[i],&S.old[i],A);}}
    S.on=o;inBench=0;u32 bad=0;for(int i=0;i<n;i++)if(S.old[i].code!=S.new_[i].code||S.old[i].steps!=S.new_[i].steps||S.old[i].hash!=S.new_[i].hash||S.old[i].len!=S.new_[i].len)bad++;S.mismatch=bad;S.benchN=0;S.benchDone++;}
  u64 t=tsc();inF=1;tFinder(f);inF=0;lastF=tsc();S.tFinder+=lastF-t;S.nFinder++;}

static int same(const u8*a,const u8*b,int n){while(n--)if(*a++!=*b++)return 0;return 1;}
static void jmp(u32 at,void*to){u8*p=(u8*)at;p[0]=0xe9;*(u32*)(p+1)=(u32)to-at-5;}
#include "g2price.c"
#include "g2script.c"
int STD DllMain(void*me,u32 why,void*r){
  if(why!=1)return 1;
  if(!same((u8*)0x68d3d0,(const u8*)"\x55\x8b\xec\x83\xe4\xf8\x83\xec\x60",9)||!same((u8*)0x68c9a0,(const u8*)"\x53\x56\x57\x8b\xf9\x8b\x47\x4c",8)||!same((u8*)0x68de30,(const u8*)"\x53\x55\x56\x8b\xf1\x8a\x46\x2c",8)||!same((u8*)0x633980,(const u8*)"\x55\x8b\xec\x83\xe4\xf8\x81\xec\xb4",9))return 1;
  void*(STD*gpa)(void*,const char*)=*(void**)IAT_GPA;void*(STD*gmh)(const char*)=*(void**)IAT_GMH;void*k=gmh("kernel32.dll");
  int(STD*prot)(void*,u32,u32,u32*)=gpa(k,"VirtualProtect");int(STD*pin)(u32,void*,void**)=gpa(k,"GetModuleHandleExA");vAlloc=gpa(k,"VirtualAlloc");void*self;u32 o;
  if(!prot||!pin||!vAlloc||!pin(5,(void*)&DllMain,&self))return 1;
  if(!prot((void*)0x633000,0x5c000,0x40,&o))return 1;
  jmp(0x68d3d0,myStep);jmp(0x68c9a0,myClear);jmp(0x68de30,myFind);jmp(0x633980,myFinder);
  u32 o2;prot((void*)0x633000,0x5c000,o,&o2);S.patched=1;pricePatch(prot);scriptPatch(prot);return 1;}
