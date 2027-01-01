#!/usr/bin/env python3
"""Read-only aggregate census using actual VEH parse bodies; no asset payload is written."""
import argparse
import hashlib
import json
import os
import pathlib
import stat
import struct
import subprocess
import tempfile

REPO = pathlib.Path(__file__).resolve().parent.parent
MAX_BYTES = 48 * 1024 * 1024
MAX_FILE = 16 * 1024 * 1024

def extract(text, marker):
    start=text.index(marker); i=text.index('{',start); depth=0; quote=None; escape=block=line=False
    while i<len(text):
        c=text[i]; nxt=text[i+1] if i+1<len(text) else ''
        if block:
            if c=='*' and nxt=='/': block=False; i+=1
        elif line:
            if c=='\n': line=False
        elif quote:
            if escape: escape=False
            elif c=='\\': escape=True
            elif c==quote: quote=None
        elif c=='/' and nxt=='*': block=True; i+=1
        elif c=='/' and nxt=='/': line=True; i+=1
        elif c in ('"',"'"): quote=c
        elif c=='{': depth+=1
        elif c=='}':
            depth-=1
            if not depth:return text[start:i+1]
        i+=1
    raise ValueError(marker)

def stable(st):
    return st.st_dev, st.st_ino, st.st_size, st.st_mtime_ns, st.st_ctime_ns

def collect(root, suffix):
    root=pathlib.Path(root).resolve(strict=True)
    if not root.is_dir(): raise RuntimeError('root is not a directory')
    frames=[]; records=[]; skipped=0; total=0
    def onerror(e): raise e
    for folder, dirs, files, dfd in os.fwalk(root,topdown=True,follow_symlinks=False,onerror=onerror):
        for name in list(dirs):
            st=os.stat(name,dir_fd=dfd,follow_symlinks=False)
            if stat.S_ISLNK(st.st_mode): dirs.remove(name);skipped+=1
            elif not stat.S_ISDIR(st.st_mode): raise RuntimeError('directory type changed')
        dirs.sort()
        for name in sorted(files):
            st=os.stat(name,dir_fd=dfd,follow_symlinks=False)
            if stat.S_ISLNK(st.st_mode): skipped+=1;continue
            if not name.lower().endswith(suffix):continue
            if not stat.S_ISREG(st.st_mode): raise RuntimeError('eligible entry is not regular')
            if st.st_size>MAX_FILE: raise RuntimeError('per-file read budget exceeded')
            fd=os.open(name,os.O_RDONLY|os.O_NOFOLLOW,dir_fd=dfd)
            try:
                before=os.fstat(fd)
                if stable(st)!=stable(before):raise RuntimeError('entry changed before read')
                with os.fdopen(fd,'rb',closefd=False) as f:data=f.read(MAX_FILE+1)
                after=os.fstat(fd)
                if stable(before)!=stable(after) or len(data)!=before.st_size:raise RuntimeError('file changed or short read')
            finally:os.close(fd)
            if len(data)>=16 and data[:4]==b'\x0f\xb1\xff\xff':raise RuntimeError('JCA encoded file needs a real decoder')
            total+=len(data)
            if total>MAX_BYTES:raise RuntimeError('aggregate read budget exceeded')
            rel=os.path.relpath(os.path.join(folder,name),root)
            records.append((os.fsencode(rel),hashlib.sha256(data).digest()))
            frames.append(struct.pack('<I',len(data))+data)
    manifest=hashlib.sha256()
    for rel,digest in sorted(records):manifest.update(struct.pack('<I',len(rel))+rel+digest)
    return b''.join(frames),len(frames),skipped,total,manifest.hexdigest()

def summarize(rows):
    cols=['entries','line_clipped','upgrades_value_clipped','headphysics_value_clipped','hdvehicle_value_clipped','unconsumed_tail','embedded_nul','hdv_key','hdv_nonempty','upgrades_key','upgrades_nonempty','headphysics_key','headphysics_nonempty']
    result={'files':len(rows),'cap768':{},'cap256':{}}
    for name,offset in [('cap768',0),('cap256',13)]:
        subset=[row[offset:offset+13] for row in rows]
        result[name]={key:sum(1 for row in subset if row[i]) for i,key in enumerate(cols[1:],1)}
        result[name]['reads_failed']=sum(row[0]<0 for row in subset)
        result[name]['zero_entries']=sum(row[0]==0 for row in subset)
        for key,pos in [('hdv',7),('upgrades',9),('headphysics',11)]:
            result[name][key+'_missing']=sum(row[0]>=0 and not row[pos] for row in subset)
            result[name][key+'_empty']=sum(row[0]>=0 and row[pos] and not row[pos+1] for row in subset)
    result['legacy_precondition_suppressed']={
      'hdv_768':sum(1 for r in rows if r[8] and (r[1] or r[4] or r[5] or r[6])),
      'upgrade_768':sum(1 for r in rows if r[10] and (r[1] or r[2] or r[5] or r[6])),
      'head_256':sum(1 for r in rows if r[25] and (r[14] or r[16] or r[18] or r[19]))}
    return result

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--gtr2-root',required=True);ap.add_argument('--rf1-root',required=True);args=ap.parse_args()
    hdr=(REPO/'game/physics_internal.h').read_text();src=(REPO/'game/physics_files.c').read_text()
    types=hdr[hdr.index('typedef struct Kv {'):hdr.index('} Kv;')+len('} Kv;')]
    types+='\n'+hdr[hdr.index('typedef struct KvParseObservation {'):hdr.index('} KvParseObservation;')+len('} KvParseObservation;')]
    markers=['void strip_comment(','static int parse_tuple(','static float kv_apply(','static int kv_match(','int parse_kv_observed(','int read_kv_observed(','const Kv *kv_find(']
    with tempfile.TemporaryDirectory(prefix='veh-guard-census.') as tmp:
        p=pathlib.Path(tmp);(p/'types.inc').write_text(types);(p/'bodies.inc').write_text('\n'.join(extract(src,x) for x in markers));exe=p/'census'
        subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I',str(REPO/'game'),'-I',str(p),str(REPO/'tools/veh_guard_census.c'),str(REPO/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True,timeout=60)
        output={}
        for label,root,suffix in [('gtr2',args.gtr2_root,'.car'),('rf1',args.rf1_root,'.veh')]:
            frames,count,skipped,size,manifest=collect(root,suffix)
            r=subprocess.run([str(exe)],input=frames,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,timeout=60)
            rows=[list(map(int,line.split())) for line in r.stdout.splitlines()]
            if len(rows)!=count or any(len(row)!=26 for row in rows):raise RuntimeError('incomplete census response')
            output[label]=summarize(rows);output[label].update({'symlinks_skipped':skipped,'bytes':size,'relative_paths_and_contents_sha256':manifest})
        print(json.dumps(output,indent=2,sort_keys=True))
if __name__=='__main__': main()
