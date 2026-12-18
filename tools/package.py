"""Make a portable release with source, binaries and a cloneable Git history."""
import subprocess as sp
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
import struct

def git(*args):
    return sp.check_output(['git',*args]).decode().strip()

if git('status','--porcelain'):
    raise SystemExit('Commit changes before packaging')
out=Path('dist')
for arch,machine,elf in [('x86',332,1),('x86_64',34404,2)]:
    exe=(out/('win-'+arch)/'Abyss09.exe').read_bytes()
    offset=struct.unpack_from('<I',exe,60)[0]
    assert exe[offset:offset+4]==b'PE\0\0'
    assert struct.unpack_from('<H',exe,offset+4)[0]==machine
    linux=(out/('abyss-linux-'+arch)).read_bytes()
    assert linux[:5]==b'\x7fELF'+bytes([elf])
    assert struct.unpack_from('<H',linux,18)[0]==(3 if elf==1 else 62)
git('bundle','create','dist/Abyss09.bundle','main')
git('bundle','verify','dist/Abyss09.bundle')
with ZipFile(out/'Abyss09.zip','w',ZIP_DEFLATED) as z:
    for name in git('ls-files').splitlines():
        z.write(name)
    for name in ['Abyss09.html','abyss.wasm','dive.bin','rom.h','abyss-linux-x86','abyss-linux-x86_64']:
        z.write(out/name)
    for arch in ('x86','x86_64'):
        for name in ('Abyss09.exe','SDL2.dll','LICENSE-SDL2.txt'):
            z.write(out/('win-'+arch)/name)
    z.write(out/'Abyss09.bundle','Abyss09.bundle')
    z.writestr('history.txt',git('log','--reverse','--format=%h %s')+'\n')
with ZipFile(out/'Abyss09.zip') as z:
    assert z.testzip() is None
    print('Verified',len(z.namelist()),'entries at',git('rev-parse','--short','HEAD'))

