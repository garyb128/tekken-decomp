"""sweep.py SECONDS FUNC... : hill-climb scratch/draft/FUNC.c over local types, statement order and small rewrites"""
import sys,os,re,difflib,tempfile,time,json,itertools,random
from multiprocessing import Pool
sys.path[:0]=['tools','.']
import compare,build
os.chdir(build.ROOT)
TY=['s32','u32','s16','u16','u8','s8']
R=re.compile(r'\b(?:v[01]|a[0-3]|t[0-9]|s[0-8]|at)\b')
W={}
def score(a):
    f,t=a
    try:
        with tempfile.TemporaryDirectory(dir='/dev/shm') as d:
            open(d+'/x.c','w').write(t); build.compile_c(d+'/x.c',d+'/o'); g=compare.trim(compare.dump(d+'/o')[f])
            if f not in W: W[f]=compare.want(f,d)
            w=W[f]
        if g==w: return 9
        m=lambda x:[R.sub('r',l) for l in x]
        r=lambda x,y:difflib.SequenceMatcher(None,x,y,autojunk=False).ratio()
        return r(m(g),m(w))+r(g,w)*.5
    except (Exception, SystemExit): return -1
def body(t,f):
    m=re.search(r'^\w[^\n;]*\b%s\([^;\n]*\{\n.*?^\}\n'%f,t,re.S|re.M); return m.start(),m.end()
def variants(t,f):
    a,b=body(t,f); L=t[a:b].split('\n'); H,T=t[:a],t[b:]; out=[]
    mk=lambda l:out.append(H+'\n'.join(l)+T)
    for i,l in enumerate(L):
        for m in re.finditer(r'(?<![\w(])(s32|u32|s16|u16|u8|s8|int|unsigned short) (?=\w+[,;) =])' ,l):      # types of parameters and locals
            for y in TY:
                if y!=m[1]: mk(L[:i]+[l[:m.start()]+y+' '+l[m.end():]]+L[i+1:])
        if i+1<len(L) and l.endswith(';') and L[i+1].endswith(';') and len(l)-len(l.lstrip())==len(L[i+1])-len(L[i+1].lstrip()): # swap neighbours
            mk(L[:i]+[L[i+1],l]+L[i+2:])
            if i+2<len(L) and L[i+2].endswith(';') and len(l)-len(l.lstrip())==len(L[i+2])-len(L[i+2].lstrip()): mk(L[:i]+[L[i+1],L[i+2],l]+L[i+3:]); mk(L[:i]+[L[i+2],l,L[i+1]]+L[i+3:])
        m=re.match(r'( *for \()([^;]*); ([^;]*); (.*)\) \{$',l)
        if m:
            for g in (2,4):
                q=m[g].split(', ')
                if len(q)==2: r=[m[1],m[2],'; ',m[3],'; ',m[4],') {']; r[{2:1,4:5}[g]]=q[1]+', '+q[0]; mk(L[:i]+[''.join(r)]+L[i+1:])
            if ', ' in m[2]: q=m[2].split(', '); mk(L[:i]+['    '+q[0]+';',m[1]+', '.join(q[1:])+'; '+m[3]+'; '+m[4]+') {']+L[i+1:])
        m=re.match(r'( +)(\w+) = (.*);$',l)
        if m:
            mk(L[:i]+[m[1]+'do {',l,m[1]+'} while (0);']+L[i+1:])
            for o in re.finditer(r'\((\w+)\)',m[3]): pass
        m=re.match(r'( +)(?:s32|u32|s16|u16|u8|s8|\w+ \*)(?: |(?<=\*))(\w+) = (.*);$',l)      # inline a once-assigned local / split declaration
        if m:
            r=[re.sub(r'(?<![\w.>])%s\b'%m[2],'('+m[3].replace('\\','\\\\')+')',x) for x in L[i+1:]]; mk(L[:i]+r)
        for m in re.finditer(r'(?<=[ (])([\w\[\].>-]+) ([+*|&^]) ([\w\[\].>-]+)(?=[;,)])',l): mk(L[:i]+[l[:m.start()]+m[3]+' '+m[2]+' '+m[1]+l[m.end():]]+L[i+1:])
        for m in re.finditer(r'\((s16|u16|u8|s8|s32|u32)\) ?(?=[\w(])',l):
            for y in TY+['']:
                if y!=m[1]: mk(L[:i]+[l[:m.start()]+(f'({y}) ' if y else '')+l[m.end():]]+L[i+1:])
        m=re.match(r'( +)(?:s32|u32|s16|u16|u8|s8) \w+(, \w+)+;$',l)
        if m:
            ty,ns=l.strip()[:-1].split(' ',1); ns=ns.split(', ')
            for n in ns: mk(L[:i]+[f'{m[1]}{ty} {n};',f'{m[1]}{ty} {", ".join(x for x in ns if x!=n)};']+L[i+1:]); mk(L[:i]+[f'{m[1]}{ty} {", ".join(x for x in ns if x!=n)};',f'{m[1]}{ty} {n};']+L[i+1:])
    if 'unused' not in t[a:b]:
        for k in (2,4): mk([L[0],f'    s32 unused[{k}];']+L[1:])
    # one-field struct tables
    for m in re.finditer(r'^extern (s32|u32|s16|u16|u8|s8) (D_\w+)\[\];$',H,re.M):
        out.append(H[:m.start()]+f'typedef struct {{ {m[1]} v; }} T{m[2]};\nextern T{m[2]} {m[2]}[];'+H[m.end():]+re.sub(r'(%s\[(?:[^\[\]]|\[[^\]]*\])*\])'%m[2],r'\1.v',t[a:b])+T)
        out.append(H[:m.start()]+f'extern {m[1]} {m[2]};'+H[m.end():]+re.sub(r'%s\[((?:[^\[\]]|\[[^\]]*\])*)\]'%m[2],r'*(\1 + &%s)'%m[2],t[a:b])+T)
    return out
if __name__=='__main__':
    T,fs=int(sys.argv[1]),sys.argv[2:]
    S={}; t0=time.time(); random.seed(1)
    with Pool(28) as P:
        cur={}
        for f in fs:
            t=open(f'scratch/draft/{f}.c').read(); cur[f]=[(score((f,t)),t)]
        seen={f:set() for f in fs}; base={f:cur[f][0][0] for f in fs}; done=set()
        while time.time()-t0<T and len(done)<len(fs):
            jobs=[]
            for f in fs:
                if f in done: continue
                k=0
                for s,t in cur[f]:
                    if t in seen[f]: continue
                    seen[f].add(t); k+=1
                    v=variants(t,f); jobs+=[(f,x) for x in v if x not in seen[f]]
                    if k>=3: break
                if not k: done.add(f)
            if not jobs: break
            jobs=list(dict.fromkeys(jobs))
            for (f,t),s in zip(jobs,P.imap(score,jobs,8)): cur[f].append((s,t))
            for f in fs:
                cur[f]=sorted(dict((t,(s,t)) for s,t in cur[f]).values(),key=lambda x:-x[0])[:12]
                if cur[f][0][0]==9 and f not in done:
                    done.add(f); print('MATCH',f,flush=True); open(f'scratch/draft/{f}.c','w').write(cur[f][0][1])
        ds=json.load(open('scratch/draft.json'))
        for f in fs:
            s=cur[f][0][0]
            if s==9:
                for r in ds:
                    if r['func']==f: r['score']=1.0
            else:
                print(f,round(base[f],3),'->',round(s,3))
                if s>base[f]: open(f'scratch/draft/{f}.sweep.txt','w').write(cur[f][0][1])
        json.dump(ds,open('scratch/draft.json','w'),indent=0)
