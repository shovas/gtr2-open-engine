#!/usr/bin/env python3
"""Read-only aggregate selected-class census; never output asset paths or text."""
import argparse,hashlib,json,os,pathlib,resource,struct,subprocess,sys,tempfile
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parent))
import veh_guard_census as guarded
from veh_guard_census import collect,extract
ROOT=pathlib.Path(__file__).resolve().parent.parent
guarded.MAX_FILE=256*1024
guarded.MAX_BYTES=8*1024*1024

def summarize(blob,count):
    pos=0; groups={}; empty=0
    for _ in range(count):
        if pos+4>len(blob): raise RuntimeError('short adapter output')
        n=struct.unpack_from('<I',blob,pos)[0];pos+=4
        if pos+n>len(blob): raise RuntimeError('short selected-token output')
        token=blob[pos:pos+n].lower();pos+=n
        if not token:empty+=1;continue
        groups.setdefault(token[:15],{}).setdefault(token,0)
        groups[token[:15]][token]+=1
    if pos!=len(blob):raise RuntimeError('extra adapter output')
    collisions=[{'prefix_sha256':hashlib.sha256(k).hexdigest(),'distinct_tokens':len(v),'file_count':sum(v.values())} for k,v in groups.items() if len(v)>1]
    collisions.sort(key=lambda x:x['prefix_sha256'])
    return {'empty_selected':empty,'distinct_nonempty_tokens':sum(len(x) for x in groups.values()),'collision_group_count':len(collisions),'collision_groups':collisions}

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--gtr2-root',required=True);ap.add_argument('--rf1-root',required=True);args=ap.parse_args()
    if sys.byteorder!='little': raise RuntimeError('adapter requires little-endian host')
    src=(ROOT/'game/content.c').read_text();field=(ROOT/'game/apps_field.c').read_text()
    with tempfile.TemporaryDirectory(prefix='class-census.') as tmp:
        p=pathlib.Path(tmp); (p/'class_census_bodies.inc').write_text(extract(src,'static void read_keys(')+'\n'+extract(field,'static void first_class('))
        exe=p/'census';subprocess.run(['cc','-std=c99','-O0','-I',str(p),str(ROOT/'tools/class_standing_census.c'),'-o',str(exe)],check=True,timeout=15)
        result={}
        for label,root,suffix in [('gtr2',args.gtr2_root,'.car'),('rf1',args.rf1_root,'.veh')]:
            frames,count,skipped,size,digest=collect(root,suffix)
            at=0
            for _ in range(count):
                if at+4>len(frames): raise RuntimeError('invalid private framing')
                length=struct.unpack_from('<I',frames,at)[0]; at+=4
                if not length or length>256*1024 or at+length>len(frames):
                    raise RuntimeError('content read_text size boundary not met')
                at+=length
            if at!=len(frames): raise RuntimeError('extra private framing')
            def limits(): resource.setrlimit(resource.RLIMIT_AS,(64*1024*1024,64*1024*1024))
            env=os.environ.copy();env['LC_ALL']='C'
            r=subprocess.run([str(exe)],input=frames,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,timeout=20,preexec_fn=limits,env=env)
            result[label]=summarize(r.stdout,count)
            result[label].update(files=count,bytes=size,symlinks_skipped=skipped,reads_failed=0,relative_paths_and_contents_sha256=digest)
        print(json.dumps(result,indent=2,sort_keys=True))
if __name__=='__main__':main()
