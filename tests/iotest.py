# random reads, writes, flushes, zero writes against a model, through our build's qemu-io; then check with stock tools
import random,subprocess,os,sys
seed=int(sys.argv[1]); fmt=sys.argv[2]; R=random.Random(seed); D='/tmp/iot'; os.makedirs(D,exist_ok=True)
f=f'{D}/t{seed}.{fmt}'; size=6<<20
if os.path.exists(f): os.remove(f)
if fmt=='qcow2':
    base=f'{D}/b{seed}.raw'; model=bytearray(random.Random(seed+1).randbytes(size)); open(base,'wb').write(model)
    subprocess.check_call(['qemu-img','create','-q','-f','qcow2','-b',base,'-F','raw',f])
else:
    model=bytearray(size); open(f,'wb').write(model)
cmds=[]; 
def pat(): return R.randrange(1,256)
for i in range(1500):
    k=R.random(); n=R.choice([512,512,1024,2048,4096,4096,8192,65536,70144,200704]); o=R.randrange(0,(size-n)//512)*512
    if R.random()<.5: o=min((R.randrange(0,3)<<20)+R.randrange(0,200)*512,size-n)
    if k<.62:
        p=pat(); cmds.append(f'write -q -P {p} {o} {n}'); model[o:o+n]=bytes([p])*n
    elif k<.66: cmds.append(f'write -q -z {o} {n}'); model[o:o+n]=bytes(n)
    elif k<.70: cmds.append('flush')
    elif k<.71: cmds.append('sleep 300')
    else:
        # verify a uniform run if there is one here
        if len(set(model[o:o+n]))==1: cmds.append(f'read -q -P {model[o]} {o} {n}')
        elif len(set(model[o:o+512]))==1: cmds.append(f'read -q -P {model[o]} {o} 512')
r=subprocess.run([os.environ.get('QIO','/work/bt/qemu-io'),'-f',fmt,f],input='\n'.join(cmds)+'\nquit\n',capture_output=True,text=True)
bad=[l for l in (r.stdout+r.stderr).replace('qemu-io> ','').splitlines() if 'erif' in l or 'rror' in l or 'ailed' in l]
out=f'{D}/o{seed}.raw'; subprocess.check_call(['qemu-img','convert','-O','raw',f,out]); got=open(out,'rb').read()
chk=subprocess.run(['qemu-img','check',f],capture_output=True,text=True).stdout if fmt=='qcow2' else 'No errors'
ok=not bad and got==bytes(model) and 'No errors' in chk and r.returncode==0
print(seed,fmt,'ok' if ok else ('FAIL',bad[:3],r.returncode,got==bytes(model),chk[:80])); sys.exit(not ok)
