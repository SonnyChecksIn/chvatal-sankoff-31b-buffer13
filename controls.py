"""Exercise deliberately invalid inputs against the two compiled programs."""
from pathlib import Path
from functools import lru_cache
import subprocess,tempfile,sys,shutil,struct
root=Path(__file__).resolve().parent
def need(x):
    if not x:raise ValueError('unexpected control result')
@lru_cache(None)
def ways(n,d):
    return d*ways(n-1,d)+ways(n-1,d+1) if n else 1
def key(w):
    labels={}
    ans=0
    for i,t in enumerate(w):
        d=len(labels)
        ans+=labels.setdefault(t,d)*ways(12-i,d)
    return ans
def test(a,b,table):
    law=root/'q31.law'
    R=17086462000293
    def reject(cmd):
        run=subprocess.run(cmd,capture_output=True)
        need(run.returncode==1)
    def direct(law=law,table=table,r=R):
        return [b,'31',str(r),law,table]
    with tempfile.TemporaryDirectory() as tmp:
        d=Path(tmp)
        bad=d/'bad.law'
        for row in ('0 -1 5','0 0 0','0 1 0','1 1 1','0 1 1\n0 1 1'):
            bad.write_text(row+'\n')
            reject([a,'31',bad,'-'])
            reject(direct(law=bad))
        print('five malformed or infeasible laws rejected by both',flush=True)
        lines=law.read_text().splitlines()
        need(lines[0]=='0 28894428475186 6289943613646')
        lines[0]='0 28894428475187 6289943613646'
        bad.write_text('\n'.join(lines)+'\n')
        reject([a,'31',bad,'-'])
        reject(direct(law=bad))
        print('singleton mass plus one rejected by both',flush=True)
        v=d/'test.bin'
        shutil.copyfile(table,v)
        with v.open('r+b') as f:
            f.seek(8)
            first=f.read(1)
            need(first==bytes([7]))
            f.seek(8)
            f.write(bytes([8]))
        reject(direct(table=v))
        print('absent constant length-eight action rejected',flush=True)
        w='0121333110230'
        i=key(w)
        need(i==15477511)
        with table.open('rb') as f:
            def read(j):
                f.seek(9*j)
                return struct.unpack('<qB',f.read(9))
            x,k=read(i)
            need((x,k)==(-48934748972520,1))
            children=[key(w[1:]+a) for a in '01234']
            need(i not in children and len(set(children))==5)
            y=[read(j)[0] for j in children]
        z=-(-(sum(y[:4])+27*y[4])//31)
        M,N=35184372088832,6289943613646
        gap=(x+R-z)*M-10**14*N
        need(0<=gap<M)
        print('row',i,w,'mass',M,'gap',gap,'after minus one',gap-M,flush=True)
        with v.open('r+b') as f:
            f.seek(8)
            f.write(first)
            f.seek(9*i)
            f.write(struct.pack('<q',x-1))
        reject(direct(table=v))
        print('tight row minus one rejected',flush=True)
        reject(direct(r=R-1))
        print('rate minus one rejected',flush=True)
if __name__=='__main__':test(*(Path(x).resolve() for x in sys.argv[1:]))
