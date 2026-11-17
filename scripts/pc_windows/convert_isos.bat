@echo off
rem Extracts each Starsiege CD zip, converts the data track to an ISO, lists it with 7-Zip, then deletes the extracted .bin.
rem Reads the original zips only. Output: C:\claude\iso
set Z="C:\Program Files\7-Zip\7z.exe"
set SRC=C:\claude\other_starsiege_files
if not exist C:\claude\iso mkdir C:\claude\iso
if not exist C:\claude\iso\tmp mkdir C:\claude\iso\tmp
%Z% l "%SRC%\STARSIEGE VAULT -2015 Sirus.7z" > "C:\claude\iso\STARSIEGE VAULT.lst.txt" 2>&1
for %%N in ("Beta Disk 1 Jan 11 1999" "Players Council Dec 11 1998" "Players Council Nov 13 1998" "Players Council Oct 28 1998" "Players Council Oct 7 1998" "Players Council Sep 18 1998" "Beta Disk 2 Jan 11 1999" "STARSIEGE - English (Action Pack)" "ATR 2.1 Promotional" "STARSIEGE2 - English") do (
  echo %%~N >> C:\claude\iso\_progress.txt
  %Z% x -y -o"C:\claude\iso\tmp" "%SRC%\%%~N.zip" > nul
  powershell -NoProfile -ExecutionPolicy Bypass -File C:\claude\bin2iso.ps1 "C:\claude\iso\tmp\%%~N.bin" "C:\claude\iso\%%~N.iso" >> C:\claude\iso\_progress.txt 2>&1
  %Z% l "C:\claude\iso\%%~N.iso" > "C:\claude\iso\%%~N.lst.txt" 2>&1
  del /q "C:\claude\iso\tmp\%%~N.bin" "C:\claude\iso\tmp\%%~N.cue"
)
dir C:\claude\iso > C:\claude\iso\_listing.txt
echo done > C:\claude\iso\_done.txt
