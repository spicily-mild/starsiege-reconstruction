// order 098 strlen, retail 0x4b7885, 75 B
sprintf((char *)this + 0xe, "%d", argc < 2 ? 0 : (int)strlen(argv[1]));
return (char *)this + 0xe;
