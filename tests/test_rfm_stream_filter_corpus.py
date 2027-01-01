#!/usr/bin/env python3
"""Guarded aggregate-only streaming/legacy corpus comparison."""
import argparse,hashlib,json,os,pathlib,re,resource,statistics,struct,subprocess,sys,tempfile,time
ROOT=pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0,str(ROOT/'tools'))

def frame(data):return struct.pack('<I',len(data))+data

def main():
 ap=argparse.ArgumentParser();ap.add_argument('--gtr2-root',required=True);ap.add_argument('--rf1-root',required=True);args=ap.parse_args()
 if sys.byteorder!='little':raise RuntimeError('endian')
 sources=['game/content.c','game/content.h','game/apps_field.c','game/rfm.c','game/rfm.h','game/common.c','game/common.h','tools/veh_guard_census.py','evidence/an2/player_pit_request_input_20261231.md','tests/rfm_stream_filter_prototype.c','tests/rfm_stream_filter_corpus.c','tests/test_rfm_stream_filter_corpus.py']
 source_hash={name:hashlib.sha256((ROOT/name).read_bytes()).hexdigest() for name in sources}
 import veh_guard_census as guard
 guard.MAX_FILE=256*1024
 # collect checks its total after reading; reserve one maximum read plus a byte.
 guard.MAX_BYTES=8*1024*1024-256*1024-1
 text=(ROOT/'evidence/an2/player_pit_request_input_20261231.md').read_text()
 m=re.search(r'-CURNT Allowed Vehicles="([^"\r\n]+)"',text)
 if not m:raise RuntimeError('retained filter missing')
 retained=m.group(1).encode('ascii');words=[x for x in retained.split(b'|') if x]
 if len(retained)!=560 or len(words)!=74 or words[-2:]!=[b'2009',b'NotAI']:raise RuntimeError('retained filter mismatch')
 filters=[retained+b' !NO_AI',b'* !NO_AI']
 if hashlib.sha256(filters[0]).hexdigest()!='2319b1a02fa892011fbc2c15cf8996426b03dc1f244c309a481db1cc28745e0d':raise RuntimeError('retained filter hash mismatch')
 content=(ROOT/'game/content.c').read_text();field=(ROOT/'game/apps_field.c').read_text()
 bodies=guard.extract(content,'static void read_keys(')+'\n'+guard.extract(field,'static int has_no_ai(')
 with tempfile.TemporaryDirectory(prefix='matcher-corpus.') as d:
  p=pathlib.Path(d);(p/'corpus_bodies.inc').write_text(bodies);exe=p/'bench'
  subprocess.run(['cc','-std=c99','-O2','-ffunction-sections','-fdata-sections','-I'+str(ROOT/'game'),'-I'+str(p),str(ROOT/'tests/rfm_stream_filter_corpus.c'),str(ROOT/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True,timeout=30,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  traversal=time.monotonic();parts=[];meta={}
  for i,(label,path,suffix) in enumerate([('gtr2',args.gtr2_root,'.car'),('rf1',args.rf1_root,'.veh')]):
   frames,count,skipped,size,digest=guard.collect(path,suffix)
   expected={'gtr2':(145,283173,'9b0e69d2e450cf819d4748f32deab023ede99f08c03d68cdf52e974f862f07f2'),'rf1':(272,504750,'11f80142db5bef6e4dfe3d5e0fa21c4c0c86c48518de51c4ddb80fcd76b6f59')}
   if (count,size,digest)!=expected[label]:raise RuntimeError('corpus pin mismatch')
   at=0
   for _ in range(count):
    if at+4>len(frames):raise RuntimeError('framing')
    n=struct.unpack_from('<I',frames,at)[0];at+=4
    if not n or n>256*1024 or at+n>len(frames) or b'\0' in frames[at:at+n]:raise RuntimeError('invalid input')
    at+=n
   if at!=len(frames):raise RuntimeError('framing')
   parts.append(frame(filters[i])+struct.pack('<I',count)+frames)
   meta[label]={'files':count,'bytes':size,'symlinks_skipped':skipped,'reads_failed':0,'relative_paths_and_contents_sha256':digest,'filter_bytes':len(filters[i]),'filter_sha256':hashlib.sha256(filters[i]).hexdigest()}
  traversal_seconds=time.monotonic()-traversal
  def limits():resource.setrlimit(resource.RLIMIT_AS,(64*1024*1024,64*1024*1024))
  env=os.environ.copy();env['LC_ALL']='C';start=time.monotonic()
  run=subprocess.run([str(exe)],input=b''.join(parts),stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=30,check=True,preexec_fn=limits,env=env)
  elapsed=time.monotonic()-start
  lines=run.stdout.decode('ascii').splitlines()
  patterns=[r'SELFTEST [a-z0-9_= ]+',r'DIST [a-z0-9_= ]+',r'PARSE_SECONDS [0-9.]+',r'VERDICT [a-z0-9_= ]+',r'BATCH [a-z0-9_= .]+',r'MAXRSS_KIB [0-9]+']
  if any(not any(re.fullmatch(pat,line) for pat in patterns) for line in lines):raise RuntimeError('unexpected output')
  if len([x for x in lines if x.startswith('BATCH ')])!=20:raise RuntimeError('batch count')
  if any(hashlib.sha256((ROOT/name).read_bytes()).hexdigest()!=value for name,value in source_hash.items()):raise RuntimeError('source changed')
  samples={i:{'legacy':[],'candidate':[]} for i in (0,1)}
  for line in lines:
   if line.startswith('BATCH '):
    fields=dict(x.split('=',1) for x in line.split()[1:]);samples[int(fields['root'])][fields['mode']].append(float(fields['seconds']))
  rss_lines=[x for x in lines if x.startswith('MAXRSS_KIB ')]
  if len(rss_lines)!=1 or int(rss_lines[0].split()[1])>65536:raise RuntimeError('RSS limit')
  summaries=[]
  for root,groups in samples.items():
   if any(len(groups[mode])!=5 for mode in ('legacy','candidate')):raise RuntimeError('batch count')
   a,b=groups['legacy'],groups['candidate']
   summaries.append('SUMMARY root=%d legacy_median=%.6f legacy_range=%.6f..%.6f candidate_median=%.6f candidate_range=%.6f..%.6f ratio=%.4f'%(root,statistics.median(a),min(a),max(a),statistics.median(b),min(b),max(b),statistics.median(b)/statistics.median(a)))
  print('METADATA '+json.dumps(meta,sort_keys=True));print('TRAVERSAL_SECONDS %.6f'%traversal_seconds)
  print('SOURCE_SHA256 '+json.dumps(source_hash,sort_keys=True))
  print('\n'.join(lines));print('BENCH_WALL_SECONDS %.6f'%elapsed)
  print('\n'.join(summaries))
if __name__=='__main__':
 try:main()
 except Exception as exc:
  print('STOP '+type(exc).__name__,file=sys.stderr);sys.exit(2)
