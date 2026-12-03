// order 095 getCurrentTime, retail 0x4b759e, 49 B (the manager's float time at +0x80 converted by 0x6adc90 = ftol)
sprintf((char *)this + 0xe, "%d", (int)manager->getCurrentTime());
return (char *)this + 0xe;
