// order 123 cdAudioGetVolume, retail 0x4b9610, 35 B (cc_int): retail pushes the ADDRESS 0x4bb9c0 as the "%f" argument (a one-line function `fld [0x6f4bc4]; ret`,
// the Redbook desiredVolume getter): the 1999 source most likely forgot the parentheses (GUESS 0.4). The getter is the stand-in below.
con->printf("%f", cdAudioVolumeGetter);
return "True";
