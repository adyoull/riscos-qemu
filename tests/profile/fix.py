# fix.py SLOW FAST ts1 ts2 secs FRAMEFUNC: split each function's work into per-frame and per-second-of-the-PC's-clock
import sys,subprocess,bisect,collections
a,b=sys.argv[1:3]; t1,t2=float(sys.argv[3]),float(sys.argv[4]); S=float(sys.argv[5]); ff=sys.argv[6]
elf='../bp/qemu-fgl'
syms=sorted({(int(l.split()[0],16),l.split()[2]) for l in subprocess.check_output(['arm-linux-gnueabihf-nm',elf],text=True).splitlines() if len(l.split())==3 and l.split()[1] in 'tTwW' and '$' not in l}); ad=[s[0] for s in syms]
def rd(f):
    c=collections.Counter()
    for l in open(f):
        x,v=l.split(); v=int(v)
        if x[0]=='J': n='[translated]'
        elif x[0]=='L' or x in('fffffffe',): n='[C library]'
        elif x=='ffffffff': n='[translated]'
        else: n=syms[bisect.bisect_right(ad,int(x,16))-1][1]
        c[n]+=v
    return c
A,B=rd(a),rd(b); g1,g2=S/t1,S/t2; f1,f2=A[ff],B[ff]
# v = F*f + C*g
det=f1*g2-f2*g1; R=[]
for n in set(A)|set(B):
    F=(A[n]*g2-B[n]*g1)/det; C=(f1*B[n]-f2*A[n])/det; R.append((C/1e6,F*f2/1e6,n))
print('M instructions a second of clock: %.0f;  frame work in the fast run %.0f M; frames slow/fast %.2f'%(sum(r[0] for r in R),sum(r[1] for r in R),f1/f2))
for C,F,n in sorted(R,reverse=True)[:int(sys.argv[7])]: print('%8.2f %9.1f %s'%(C,F,n))
