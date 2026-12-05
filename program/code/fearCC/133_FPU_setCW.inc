// order 133 FPU_setCW, retail 0x4b9e62, 102 B
if (argc == 2)
{
   int cw;   // retail: 4-byte A slot (-0x994), the param is read as a word (mov dx, word ptr), so cw is an int, not an unsigned short
   sscanf(argv[1], "%x", &cw);
   m_fpuSetControlState(cw);
   con->printf("FPU_setCW: control word is set to 0x%x", (short)m_fpuGetControlState());
}
else
   con->printf("FPU_setCW( <hex value>)");
break;
