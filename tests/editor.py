a,b=open('BOAR.jsfx').read().split('@gfx 820 380')
open('headless.jsfx','w').write(a.replace('blockoff=0;','blockoff=0; gfx_w=820;gfx_h=380;\n'+b))

# Feed one keyboard event per block in the headless point-entry test.
from pathlib import Path
p=Path('headless.jsfx')
Path("pointtest.jsfx").write_text(p.read_text().replace('while((pointChar=gfx_getchar())>0)(', 'pointChar=testKey;testKey=0;pointChar>0 ? ('))
