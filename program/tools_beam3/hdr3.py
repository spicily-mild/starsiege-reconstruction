h='recon/include/esBeamRenderImage_p.h'
t=open(h).read().replace("void spawnExplosion(","void sub_492f58(")
open(h,'w').write(t)
