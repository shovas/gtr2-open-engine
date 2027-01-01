#!/usr/bin/env python3
"""Paired synthetic comparison; compiles extracted production matcher and test candidate."""
import os,pathlib,re,resource,statistics,subprocess,sys,tempfile,time
root=pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0,str(root/'tools'))
from veh_guard_census import extract
src=(root/'game/rfm.c').read_text()
def typedef(start,end):return src[src.index(start):src.index(end,src.index(start))+len(end)]
types=typedef('typedef struct FilterTerm {','} FilterTerm;')+'\n'+typedef('typedef struct RfmMatchAllocator {','} RfmMatchAllocator;')
names=['checked_term_bytes','checked_term_growth','checked_ascii_cmp','checked_term_cmp','checked_has_term','rfm_match_checked_impl']
functions='\n'.join(extract(src,'static '+('RfmMatchStatus ' if n=='rfm_match_checked_impl' else 'int ')+n+'(') for n in names)
candidate=r'''static int checked_ascii_cmp(const char *a,const char *b,size_t length) {
 size_t i=0;
 while(length-i>=sizeof(uint64_t)){
  uint64_t x,y;memcpy(&x,a+i,sizeof(x));memcpy(&y,b+i,sizeof(y));
  if(x!=y)for(size_t k=0;k<sizeof(x);k++){
   unsigned char c=(unsigned char)a[i+k],d=(unsigned char)b[i+k];
   if(c>=0x41&&c<=0x5a)c=(unsigned char)(c+0x20);
   if(d>=0x41&&d<=0x5a)d=(unsigned char)(d+0x20);
   if(c!=d)return c<d?-1:1;
  }
  i+=sizeof(x);
 }
 for(;i<length;i++){
  unsigned char c=(unsigned char)a[i],d=(unsigned char)b[i];
  if(c>=0x41&&c<=0x5a)c=(unsigned char)(c+0x20);
  if(d>=0x41&&d<=0x5a)d=(unsigned char)(d+0x20);
  if(c!=d)return c<d?-1:1;
 }
 return 0;
}'''
oldcmp=extract(src,'static int checked_ascii_cmp(')
assert functions.count(oldcmp)==1
# Keep the pre-change bytewise baseline stable even after an accepted integration.
baseline=r'''static int checked_ascii_cmp(const char *a, const char *b, size_t length) {
    size_t i;
    for (i = 0; i < length; i++) {
        unsigned char x = (unsigned char)a[i], y = (unsigned char)b[i];
        if (x == y) continue;
        if (x >= 0x41 && x <= 0x5a) x = (unsigned char)(x + 0x20);
        if (y >= 0x41 && y <= 0x5a) y = (unsigned char)(y + 0x20);
        if (x != y) return x < y ? -1 : 1;
    }
    return 0;
}'''
functions=functions.replace(oldcmp,baseline,1)

def unit(prefix,body):
 body=types+'\n'+body
 for name in ['FilterTerm','RfmMatchAllocator']+names:
  new=prefix+('_ascii_cmp' if name=='checked_ascii_cmp' else '_'+name)
  body=re.sub(r'\b'+name+r'\b',new,body)
 body=body.replace('static int '+prefix+'_ascii_cmp(', 'int '+prefix+'_ascii_cmp(')
 return '#include "rfm.h"\n#include <stdint.h>\n#include <stdlib.h>\n#include <string.h>\n#include <strings.h>\n#define FILTER_TERMS 48\n'+body+'\nint '+prefix+'_match(const char *f,const char *p){int out=-1; const '+prefix+'_RfmMatchAllocator a={malloc,free}; return '+prefix+'_rfm_match_checked_impl(f,p,&out,&a)==RFM_MATCH_OK?out:-1;}\n'
with tempfile.TemporaryDirectory(prefix='rfm-fold-cost.') as d:
 p=pathlib.Path(d);(p/'base.c').write_text(unit('base',functions));(p/'candidate.c').write_text(unit('candidate',functions.replace(baseline,candidate)));exe=p/'bench'
 subprocess.run(['cc','-O2','-std=c99','-I'+str(root/'game'),str(root/'tests/rfm_fold_cost_compare.c'),str(p/'base.c'),str(p/'candidate.c'),'-o',str(exe)],check=True,timeout=30)
 def limits():resource.setrlimit(resource.RLIMIT_AS,(64*1024*1024,64*1024*1024))
 env=os.environ.copy();env['LC_ALL']='C';start=time.monotonic()
 r=subprocess.run([str(exe)],text=True,capture_output=True,check=True,timeout=30,preexec_fn=limits,env=env)
 elapsed=time.monotonic()-start;print(r.stdout,end=''); measurements={i:{'baseline':[],'candidate':[]} for i in range(8)};rss=None
 for line in r.stdout.splitlines():
  fields=line.split()
  if fields and fields[0]=='SAMPLE':
   v=dict(x.split('=',1) for x in fields[1:]);measurements[int(v['scenario'])][v['mode']].append(float(v['seconds']))
  if fields and fields[0]=='MAXRSS_KIB':rss=int(fields[1])
 if rss is None or any(len(v[m])!=5 for v in measurements.values() for m in ('baseline','candidate')):raise RuntimeError('incomplete measurements')
 ratios={i:statistics.median(v['candidate'])/statistics.median(v['baseline']) for i,v in measurements.items()}
 for i in range(8):
  v=measurements[i];print('SUMMARY scenario=%d baseline_median=%.6f baseline_range=%.6f..%.6f candidate_median=%.6f candidate_range=%.6f..%.6f ratio=%.4f'%(i,statistics.median(v['baseline']),min(v['baseline']),max(v['baseline']),statistics.median(v['candidate']),min(v['candidate']),max(v['candidate']),ratios[i]))
 passes=ratios[0]<=1.10 and ratios[1]<=0.75 and ratios[3]<=0.75 and elapsed<=30 and rss<=65536
 print('GUARD elapsed=%.6f maxrss_kib=%d decision=%s'%(elapsed,rss,'PASS' if passes else 'REJECT'))
 if not passes:sys.exit(3)
