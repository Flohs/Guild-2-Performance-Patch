// ---- workers who run in circles: a repair in the game's own script Library/f.lua, made while the game reads it. No file is changed.
// If the entrance of a building is blocked, f_MoveTo beams the worker in and marks him ("BlockLocB"). After that it sends him out again
// before every errand, even one inside the same building, and the next round beams him back in. Now he only leaves for a destination
// outside. GetDistance adds 500 for each side that is indoors, so exactly 1000 means: the same building.
//
// The game keeps the text of its scripts in every save, and for each running script the number of the instruction it has reached. After
// loading it goes on there. Two things follow, and breaking either one stops running scripts with "attempt to concatenate a function value":
// - A text from a save must not be changed. So this happens where 0x5fa910 reads a script line by line from the disk.
// - Saves mix old positions with the new text. So the new lines compile to exactly as many instructions as the old ones (28 for the whole
//   block), with the call of f_ExitCurrentBuilding at the same place (23). Count again before you change a word of them.
// The game finds file and line of an error by counting lines, so their number stays the same, too.
typedef struct Scr{u32 magic,patched,lines,fixed;}Scr;
__declspec(dllexport) volatile Scr SC={0x52435332};
static const char*const lnOld[3]={"if HasProperty(Owner,\"BlockLocB\") then",
  "if SimIsInside(Owner) and (GetProperty(Owner,\"BlockLocB\") == GetInsideBuildingID(Owner)) then",
  "f_ExitCurrentBuilding(Owner)"},
 *const lnNew[3]={"do local b = GetInsideBuildingID(Owner)",
  "if GetProperty(Owner,\"BlockLocB\") == b then",
  "if GetID(Destination) ~= b and GetDistance(Owner, Destination) ~= 1000 then f_ExitCurrentBuilding(Owner) end"},
 *const lnFn="function MoveTo(Owner, Destination";
#define LMAX 0x1000
static char*(*gets_)(char*,int,void*);
static char ahead[2][LMAX];static int nAhead,iAhead,inMove;static void*rdF; // lines read in advance; inside MoveTo; the file
static int blank(char c){return c==' '||c=='\t'||c=='\r'||c=='\n';}
static u32 len(const char*s){u32 n=0;while(s[n])n++;return n;}
static int isLine(const char*b,const char*w){while(blank(*b))b++;u32 n=len(b),m=len(w);while(n&&blank(b[n-1]))n--;return n==m&&same((const u8*)b,(const u8*)w,m);}
// replaces the text of a line, keeps its indentation and its end
static void swap(char*b,const char*w){char e[4];u32 i=0,n=len(b),z=n,m=len(w),k=0;while(blank(b[i]))i++;while(z>i&&blank(b[z-1]))z--;
  while(z<n&&k<3)e[k++]=b[z++];memcpy(b+i,w,m);memcpy(b+i+m,e,k);b[i+m+k]=0;}
static char*myGets(char*b,int n,void*f){
  if(n!=LMAX)return gets_(b,n,f);
  if(f!=rdF){rdF=f;nAhead=iAhead=inMove=0;}
  if(iAhead<nAhead){memcpy(b,ahead[iAhead],len(ahead[iAhead])+1);iAhead++;return b;}
  if(!gets_(b,n,f)){rdF=0;return 0;}
  SC.lines++;const char*p=b;while(blank(*p))p++;if(same((const u8*)p,(const u8*)"function ",9))inMove=same((const u8*)p,(const u8*)lnFn,len(lnFn));
  if(!inMove||!isLine(b,lnOld[0]))return b;
  nAhead=iAhead=0;while(nAhead<2&&gets_(ahead[nAhead],LMAX,f))nAhead++;
  if(nAhead==2&&isLine(ahead[0],lnOld[1])&&isLine(ahead[1],lnOld[2])&&len(b)<256&&len(ahead[0])<256&&len(ahead[1])<256){
    swap(b,lnNew[0]);swap(ahead[0],lnNew[1]);swap(ahead[1],lnNew[2]);SC.fixed++;}
  return b;}
static void scriptPatch(int(STD*prot)(void*,u32,u32,u32*)){
  static const u32 Q[]={0x5fa983,0x5facf9};u32 o,o2;for(int i=0;i<2;i++)if(!same((u8*)Q[i],(const u8*)"\xff\x15\xf8\xf2\xad\x00",6))return;
  if(!same((u8*)0x5fa910,(const u8*)"\xb8\x20\x11\x00\x00\xe8",6)||!prot((void*)0x5fa000,0x1000,0x40,&o))return;
  gets_=*(void**)0xadf2f8;for(int i=0;i<2;i++){*(u8*)Q[i]=0xe8;*(u32*)(Q[i]+1)=(u32)myGets-Q[i]-5;*(u8*)(Q[i]+5)=0x90;}
  prot((void*)0x5fa000,0x1000,o,&o2);SC.patched=1;}
