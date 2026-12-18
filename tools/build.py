from pathlib import Path
from subprocess import run
import base64,sys,shutil,os
out=Path('dist')
def call(*args):
    print(*args,flush=True)
    run(args,check=True)
call(sys.executable,'tools/compile.py')
def cc(target,source,name,*flags):
    call('zig','cc','-target',target,'-std=c11','-O2','-Icore','-Idist',
         source,'core/vm.c',*flags,'-o',str(out/name))
for port in sys.argv[1:] or ['web']:
    if port=='web':
        cc('wasm32-freestanding','platform/web.c','abyss.wasm','-nostdlib','-Wl,--no-entry',
           *['-Wl,--export='+s for s in ['boot','tick','state','peek','score','hull','pearls','steer','render']])
        template=Path('platform/web.html')
        if template.exists():
            data=base64.b64encode((out/'abyss.wasm').read_bytes()).decode()
            (out/'Abyss09.html').write_text(template.read_text(encoding='utf8').replace('@ROM@',data),encoding='utf8')
    elif port=='linux':
        for arch in ('x86','x86_64'):
            cc(arch+'-linux-musl','platform/terminal.c','abyss-linux-'+arch,'-static','-s')
    elif port=='windows':
        sdk=Path(os.environ['SDL2_ROOT'])
        for arch,folder in [('x86','i686'),('x86_64','x86_64')]:
            lib=sdk/(folder+'-w64-mingw32')
            d=out/('win-'+arch)
            d.mkdir(exist_ok=True)
            cc(arch+'-windows-gnu','platform/sdl.c',d.name+'/Abyss09.exe',
               '-I'+str(lib/'include/SDL2'),str(lib/'lib/libSDL2.dll.a'),'-s')
            shutil.copy(lib/'bin/SDL2.dll',d)
            shutil.copy(sdk/'LICENSE.txt',d/'LICENSE-SDL2.txt')
    else: raise SystemExit('Unknown target: '+port)
