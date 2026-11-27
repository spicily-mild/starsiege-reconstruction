h='recon/include/esBeamRenderImage_p.h'
t=open(h).read().replace("   BeamHit hit;                       // +0x1c","   BeamHit *hit;                      // +0x1c (a pointer: 0x492cf8 loads it for 0x492f58; GUESS 0.3, the array of Tribes' surface list)")
t=t.replace("the hit block of 0x492f58 starts at +0x1c","a pointer to the hit block of 0x492f58 is at +0x1c")
open(h,'w').write(t)
