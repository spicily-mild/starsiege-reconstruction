# b_vehartillery 2026-12-03: blocker 0x4798f4 (vehicle_p1 aiArtilleryFired/aiArtilleryFire)

Result: not exact. The blocker is setDisplayName (0x47953c): retail keeps strlen+5 in edi and the new block in ebp (a local p whose
value is stored to strB2c and used as strcpy dest without a copy). countLiveComponents (0x479850) stays functional (eax/edx), untouched.

Round 1 (try_func strict, setDisplayName): p declared before n (83.3%), both locals at top (73.7%).
Round 2: `strB2c = new char[n]; char *p = strB2c;` 92.4% (best; 270 B vs 258, compiler copies p into edi and pushes it for strcpy's
return; retail uses ebp directly); `new char[strlen()+5]` without n 83.3%; size_t n 83.3%; strcat(p,..) 78.2%; `strB2c = p = new` 83.7%.
First difference never moved to the register assignment of retail (edi=n, ebp=p). Stop rule reached.
Work files: work/b_vehartillery/v1..v8.cpp (v3 best); nothing in recon/ changed.

```records
log
  session: b_vehartillery 2026-12-03
  text: vehicle_p1 setDisplayName 0x47953c two rounds (8 spellings), best 92.4% try_func with strB2c=new char[n]; char*p=strB2c; still 270 B vs 258 B; blocker 0x4798f4 stays
```
