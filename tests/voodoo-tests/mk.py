# ARM Linux build whose OpenGL does nothing: for profiling the PC's side of the 3D card -> bl/qemu-fgl
import subprocess,os,re,shlex
os.chdir('/work/bl')
if os.path.exists('qemu-system-i386'): os.rename('qemu-system-i386','qemu-nogl')
print(subprocess.run(['ninja','-d','keeprsp','qemu-system-i386'],capture_output=True,text=True).stdout[-300:])
cm=subprocess.check_output(['ninja','-t','commands','qemu-system-i386'],text=True).splitlines()
c=[l for l in cm if l.endswith('voodoo-nogl.c')][0]; a=shlex.split(c)
o=a[a.index('-o')+1]; keep=[]; i=0
while i<len(a):
    if a[i] in('-o','-MF','-MQ','-c'): i+=2; continue
    if a[i] in('-MD',): i+=1; continue
    keep.append(a[i]); i+=1
os.system("sed 's/#ifdef CONFIG_VOODOO_GL/#if 1/' ../q-v10.2.0/hw/display/voodoo/voodoo.c > ../fgl/voodoo.c"); keep+=['-I../q-v10.2.0/hw/display/voodoo']
for s in ('../q-v10.2.0/hw/display/voodoo/voodoo-gl.c','../fgl/voodoo.c','../fgl/fake.c'):
    subprocess.check_call(keep+['-w','-DCONFIG_VOODOO_GL','-I/work/fgl','-o','/tmp/f-'+os.path.basename(s)[:-2]+'.o','-c',s])
r=open('qemu-system-i386.rsp').read()
r=r.replace('-o qemu-system-i386 ','-o qemu-fgl ',1).replace(o,'/tmp/f-voodoo-gl.o /tmp/f-fake.o').replace(o.replace('voodoo-nogl','voodoo'),'/tmp/f-voodoo.o'); open('f.rsp','w').write(r)
l=[x for x in cm if '@qemu-system-i386.rsp' in x][-1].replace('@qemu-system-i386.rsp','@f.rsp').replace('-o qemu-system-i386 ','-o qemu-fgl ')
print(subprocess.run(l,shell=True,capture_output=True,text=True).stderr[-1500:]); os.system('ls -la qemu-fgl')
