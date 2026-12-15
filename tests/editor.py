a,b=open('BOAR.jsfx').read().split('@gfx 820 380')
open('headless.jsfx','w').write(a.replace('blockoff=0;','blockoff=0; gfx_w=820;gfx_h=380;\n'+b))
