"""vary.py FILE.c [SECONDS]: try every mix of the «a|b» choices written in FILE.c (one function at a time), keep the best in the file.
«1:a|b» ... «1:c|d» are tied: same number, same pick."""
import sys,os,re,random,time,itertools
sys.path[:0]=['tools','.']
from multiprocessing import Pool
import sweep; score=sweep.score
def picks(b):
    g={}
    for n,m in enumerate(re.finditer(r'«(?:(\d+):)?([^»]*)»',b)): g.setdefault(m[1] or f'x{n}',len(m[2].split('|')) )
    return g
def fill(b,ch):
    n=[-1]
    def r(m): n[0]+=1; return m[2].split('|')[ch[m[1] or f'x{n[0]}']].replace('¦','|')
    return re.sub(r'«(?:(\d+):)?([^»]*)»',r,b).replace('¦','|')
if __name__=='__main__':
    p=sys.argv[1]; sec=float((sys.argv+['50'])[2]); t=open(p,encoding='utf8').read()
    F=list(re.finditer(r'^(?!extern|typedef|#)[^\n]*\b(func_\w+)\([^;\n]*\{\n.*?^\}\n',t,re.S|re.M)); head=t[:F[0].start()]; jobs=[]
    for m in F:
        if '«' not in m[0]: continue
        g=picks(m[0]); allc=[dict(zip(g,c)) for c in itertools.islice(itertools.product(*[range(k) for k in g.values()]),20000)]
        random.shuffle(allc); jobs.append([m,allc])
    end=time.time()+sec; best={m[1]:(-2,None) for m,_ in jobs}; n={}
    with Pool(int(os.environ.get("J","26"))) as P:
        while time.time()<end and any(a for _,a in jobs):
            todo=[(m,c) for m,a in jobs if best[m[1]][0]<9 for c in a[:104]]
            for j in jobs: j[1]=j[1][104:]
            if not todo: break
            for (m,c),s in zip(todo,P.map(score,[(m[1],head+fill(m[0],c)) for m,c in todo],chunksize=2)):
                n[m[1]]=n.get(m[1],0)+1
                if s>best[m[1]][0]: best[m[1]]=(s,c)
    for m,a in reversed(jobs):
        s,c=best[m[1]]; t=t[:m.start()]+fill(m[0],c)+t[m.end():]; print(m[1],'MATCH' if s==9 else round(s,3),f'{n[m[1]]} tried, {len(a)} left',c)
    open(p,'w',encoding='utf8',newline='\n').write(t)
