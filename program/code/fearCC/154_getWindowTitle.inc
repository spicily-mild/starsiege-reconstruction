// order 154 getWindowTitle, retail 0x4bb10a, 43 B (0x6b3546 -> handle, 0x6b35a0(handle, buf, 0x50): GetActiveWindow/GetWindowText by call shape, GUESS)
// retail keeps the handle in a frame slot: named local (fearcc3 rule, as atoi results)
{
   HWND win = GetActiveWindow();
   GetWindowText(win, (char *)this + 0xe, 0x50);
   return (char *)this + 0xe;
}
