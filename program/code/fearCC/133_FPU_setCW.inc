// order 133 FPU_setCW, retail 0x4b9e62, 102 B
if (argc == 2)
{
   unsigned short cw;
   sscanf(argv[1], "%x", &cw);
   m_fpuSetControlState(cw);
   con->printf("FPU_setCW: control word is set to 0x%x", (short)m_fpuGetControlState());
}
else
   con->printf("FPU_setCW( <hex value>)");
break;
