"""Offline dual certificate checks. Requires Python 3.11 and a C++17 compiler."""
from pathlib import Path
from fractions import Fraction as F
import sys,subprocess,tempfile,hashlib,json
root=Path(__file__).resolve().parent
fixtures=json.loads((root/'cases.json').read_text())
S=10**14
def need(ok):
    if not ok:raise ValueError("inconsistent certificate")
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def floor(q):
    ans=16*10**7//q
    for i in range(1000,16000):
        b=i+1000;c=b+1
        T=10**15
        x=i*T//(q*1000)+1000*T//c
        for d in range(1,i//1000+1):
            m=1000*i**d
            y=(b**(d+1)-m)*c*q**d
            x-=(m*(c-1000*(d+1))*(q-1)**(d-1)*T+y-1)//y
        ans=min(ans,x//10**8)
    return ans
def endpoint(q):
    row=fixtures[str(q)]
    L=3*min(q,33)+54 if q<=36 else 174
    k=q if q<=33 else 33 if q<=36 else 40
    need(row['L']==L and k==row['source'])
    value=F(L,32*q)+F(row['rate'],S)
    display=(value*S)//1+1
    bound=floor(q)
    need(bound==row['floor'] and 0<value<F(display,S)<F(bound,10**7))
    if 31<=q<=33:
        prior=[17088292952869,16816478970678,16552876673496][q-31]
        need(row['rate']<prior)
    print(q,value,'< 0.'+str(display),'< 0.'+str(bound),flush=True)
def run(q,d):
    row=fixtures[str(q)]
    law=root/('q'+str(row['source'])+'.law')
    need(sha(law)==row['law_sha256'])
    table=d/'w.bin'
    out=subprocess.check_output([d/'check',str(q),law,table])
    need(out==(root/f'build{q}.log').read_bytes())
    need(int(out.split()[-1])==row['rate'])
    need(table.stat().st_size==27644437*9 and sha(table)==row['sha256'])
    data=subprocess.check_output([d/'independent',str(q),str(row['rate']),law,table])
    need(data==(root/f'verify{q}.log').read_bytes())
    print(data.decode().strip(),row['sha256'],flush=True)
    if q==31:
        s=subprocess.check_output([sys.executable,'-BISOWerror',root/'controls.py',d/'check',d/'independent',table])
        need(s==(root/'controls.log').read_bytes())
        print(s.decode(),end='',flush=True)
    table.unlink()
    endpoint(q)
if __name__=='__main__':
    allq=sorted(map(int,fixtures))
    if sys.argv[1:]==['--summary']:
        print('Price arithmetic only')
        for q in allq:endpoint(q)
    else:
        todo=list(map(int,sys.argv[1:])) or allq
        need(len(set(todo))==len(todo) and set(todo)<=set(allq))
        with tempfile.TemporaryDirectory(dir=Path.cwd()) as tmp:
            d=Path(tmp)
            for s in ('check','independent'):
                subprocess.run(['g++','-std=c++17','-O3','-fopenmp',root/(s+'.cpp'),'-o',d/s],check=True)
            for q in todo:run(q,d)
