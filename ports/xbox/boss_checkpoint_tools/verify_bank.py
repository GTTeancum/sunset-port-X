#!/usr/bin/env python3
from pathlib import Path
import argparse,struct,re,json
p=argparse.ArgumentParser()
p.add_argument('folder',type=Path)
p.add_argument('--ranks',nargs='+',type=int,default=[4])
p.add_argument('--loops',nargs='+',type=int,default=[0])
p.add_argument('--warm-proofs',type=Path)
p.add_argument('--cold-proofs',type=Path)
a=p.parse_args()
seen={}
for f in sorted(a.folder.glob('ssr-br34575253-*.dat')):
    d=f.read_bytes()
    m,n,assets,stage,loop,seats,chars,diff,region,h=struct.unpack_from('<10I',d)
    assert m==0x34575253 and n==len(d)==63796 and assets==0xf49704c7 and region==0,f
    assert f.name==f'ssr-br{m:08X}-{stage+1}-{seats:x}-{chars:08x}-{diff}-{region}-{loop}.dat',f
    assert chars==sum(i<<(8*i) for i in range(4) if seats&(1<<i)),f
    calc=2166136261
    for byte in d[:36]+d[40:]: calc=((calc^byte)*16777619)&0xffffffff
    assert calc==h,f
    key=(stage+1,seats,loop,diff)
    assert key not in seen
    seen[key]=f.name
expected={(s,m,l,d) for s in range(1,9) for m in range(1,16) for d in a.ranks for l in a.loops}
missing=expected-set(seen)
assert not missing,sorted(missing)
warm_spawns=[]
def proof(root,key,warm):
    stage,mask,loop,diff=key
    txt=(root/f'{stage}-{mask:x}-{loop}-{diff}.log').read_text()
    f=re.search(r'SPAWN stage=(\d+) mask=([0-9a-f]+) frame=(\d+) loop=(\d+) region=(\d+) health=(\d+)',txt)
    assert f,(key,txt)
    assert int(f[1])==stage and int(f[2],16)==mask and int(f[4])==loop and int(f[5])==0
    assert f'warp={int(warm)} spawned={f[3]}' in txt,(key,txt)
    return int(f[3]),int(f[6])
if a.warm_proofs:
    for key in sorted(expected):
        nw,hp=proof(a.warm_proofs,key,True)
        if a.cold_proofs:
            old,hp_old=proof(a.cold_proofs,key,False)
            assert hp==hp_old,(key,hp_old,hp)
        warm_spawns.append(nw)
print(json.dumps({'keys':len(expected),'rank':a.ranks,'loops':a.loops,'bank_bytes_raw':sum((a.folder/seen[k]).stat().st_size for k in expected),'warm_native_spawn_proofs':len(warm_spawns),'warm_spawn_range':[min(warm_spawns),max(warm_spawns)] if warm_spawns else None}))
