"""Run tests/try.cpp against the combined JSFX editor, including real mouse hit tests."""
import re,subprocess,sys,tempfile,shutil
from pathlib import Path
for name in sys.argv[2:] or ["BOAR + Strex.jsfx"]:
    a,b=re.split(r"@gfx \d+ \d+",Path(name).read_text(),maxsplit=1)
    if name.endswith("BOAR + Strex.jsfx"):
        b=b.replace('while((pointChar=gfx_getchar())>0)(', 'pointChar=keyTest;keyTest=0;pointChar>0 ? (')
    with tempfile.TemporaryDirectory() as tmp:
        shutil.copytree(Path('shared'),Path(tmp,'shared'))
        Path(tmp,"try.jsfx").write_text(a.replace("@block\n","@block\ngfx_w=820;gfx_h=uiTestHeight>0 ? uiTestHeight : 536;\n"+b+"\n"))
        subprocess.run([Path(sys.argv[1]).resolve()],cwd=tmp,check=True)
