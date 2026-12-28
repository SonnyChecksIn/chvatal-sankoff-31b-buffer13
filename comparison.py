"""Separate exact rational check of each comparison against the full formula family."""
from pathlib import Path
from fractions import Fraction as F
import json
d=Path(__file__).resolve().parent
def check(q,target):
    if not F(16,q)>=target:raise ValueError(q)
    # Drop all cell evaluations whose lower bound already follows from b_d <= u.
    for n in range(1000,16000):
        x=F(n,1000)
        a=1000
        right=F(a,n+1001)
        if x/q+right-(n//1000)*F(a,n+a)/q>=target:continue
        r=x/q+right
        for i in range(1,n//1000+1):
            z=F(a*n**i,(n+a)**(i+1))
            r-=F((q-1)**(i-1),q**i)*z/(1-z)*(1-right*(i+1))
        if r<target:raise ValueError((q,n,r))
    print(q,'all cells and tail pass',flush=True)
if __name__=='__main__':
    for key,case in json.loads((d/'cases.json').read_text()).items():
        check(int(key),F(case['floor'],10**7))
