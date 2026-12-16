from pathlib import Path
import re,subprocess,sys,tempfile,shutil
a,b=re.split(r"@gfx \d+ \d+",Path("BOAR + Strex.jsfx").read_text(),maxsplit=1)
b=b.replace('while((pointChar=gfx_getchar())>0)(', 'pointChar=keyTest;keyTest=0;pointChar>0 ? (')
with tempfile.TemporaryDirectory() as tmp:
    shutil.copytree(Path('shared'),Path(tmp,'shared'))
    Path(tmp,"pads-ui.jsfx").write_text(a.replace("@block\n","@block\ngfx_w=820;gfx_h=536;\n"+b+"\n"))
    subprocess.run([Path(sys.argv[1]).resolve()],cwd=tmp,check=True)
