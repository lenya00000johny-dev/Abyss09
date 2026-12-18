"""Native and Wasm differential tests; run from repository root."""
import os, sys
import re
import subprocess
from pathlib import Path

def invoke(*args):
    print(*args,flush=True)
    result=subprocess.run(args,check=True,text=True,stdout=subprocess.PIPE)
    print(result.stdout,end='')
    return result.stdout

def checksum(log):
    match=re.search(r'50000 ticks: ([0-9a-f]{8})',log)
    if not match:
        raise RuntimeError('Missing state hash')
    return match[1]

invoke(sys.executable,'tests/compiler_test.py')
hashes=[checksum(invoke('node','tests/web.js'))]
targets=['x86-windows-gnu','x86_64-windows-gnu'] if os.name=='nt' else ['native']
for target in targets:
    binary=Path('dist')/('test-'+target+('.exe' if os.name=='nt' else ''))
    flags=['-target',target] if target!='native' else []
    invoke('zig','cc',*flags,'-std=c11','-Wall','-Wextra','-Werror','-Icore','-Idist',
           'tests/test.c','core/vm.c','-o',str(binary))
    hashes.append(checksum(invoke(str(binary))))
if len(set(hashes))!=1:
    raise RuntimeError('Different states: '+str(hashes))
print('All state hashes match:',hashes[0])
if os.name=='nt':
    for exe in Path('dist').glob('win-*/Abyss09.exe'):
        env=dict(os.environ,SDL_VIDEODRIVER='dummy',ABYSS_SMOKE='1')
        subprocess.run([str(exe)],env=env,check=True,timeout=12)
        print(exe,'SDL startup passed')
