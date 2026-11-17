@echo off
rem Pulls selected files out of the converted ISOs and the Vault 7z into C:\claude\pick (read-only on sources).
set Z="C:\Program Files\7-Zip\7z.exe"
set I=C:\claude\iso
set P=C:\claude\pick
if not exist %P% mkdir %P%
%Z% e -y -o"%P%\oct07" "%I%\Players Council Oct 7 1998.iso" "Starsiege\starsiege.exe" "Starsiege\recordings\*" > nul
%Z% e -y -o"%P%\sep18" "%I%\Players Council Sep 18 1998.iso" "Starsiege\rbStarsiege.exe" > nul
%Z% e -y -o"%P%\beta1" "%I%\Beta Disk 1 Jan 11 1999.iso" "setup\data1.cab" "setup\data1.hdr" > nul
%Z% e -y -o"%P%\dec11" "%I%\Players Council Dec 11 1998.iso" "Setup\data1.cab" > nul
%Z% e -y -o"%P%\nov13" "%I%\Players Council Nov 13 1998.iso" "Setup\data1.cab" > nul
%Z% e -y -o"%P%\oct28" "%I%\Players Council Oct 28 1998.iso" "Setup\data1.cab" > nul
%Z% e -y -o"%P%\vault" "C:\claude\other_starsiege_files\STARSIEGE VAULT -2015 Sirus.7z" "Starsiege\1.005test.exe" > nul
dir /s %P% > %P%\_listing.txt
echo done > %P%\_done.txt
