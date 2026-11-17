@echo off
rem Starsiege project: headless Ghidra import + names + Borland convention + decompiled C export.
rem Usage:  run_ghidra_export.bat          -> export ALL functions (slow: may take hours)
rem         run_ghidra_export.bat focus    -> export only the ~90 functions in ss_focus.txt (minutes)
setlocal
set ROOT=C:\claude
set GHIDRA=
for /d %%D in ("%ROOT%\ghidra_*") do set GHIDRA=%%D
if "%GHIDRA%"=="" ( echo Could not find a ghidra_* folder in %ROOT%. Unzip Ghidra there first. & pause & exit /b 1 )
echo Using Ghidra in %GHIDRA%
set OUT=%ROOT%\ghidra_export
set ONLY=
if /i "%~1"=="focus" (
  set "OUT=%ROOT%\ghidra_export_focus"
  set "ONLY=%ROOT%\ss_focus.txt"
)
if not exist "%ROOT%\ghidra_proj" mkdir "%ROOT%\ghidra_proj"
if exist "%ROOT%\ghidra_proj\Starsiege.rep" (
  call "%GHIDRA%\support\analyzeHeadless.bat" "%ROOT%\ghidra_proj" Starsiege -process Starsiege_1004.exe -noanalysis -scriptPath "%ROOT%" -postScript SSExport.java "%ROOT%\ss_names.tsv" "%OUT%" %ONLY% -log "%ROOT%\ghidra_headless.log"
) else (
  call "%GHIDRA%\support\analyzeHeadless.bat" "%ROOT%\ghidra_proj" Starsiege -import "%ROOT%\Starsiege_1004.exe" -processor x86:LE:32:default -cspec borlandcpp -scriptPath "%ROOT%" -postScript SSExport.java "%ROOT%\ss_names.tsv" "%OUT%" %ONLY% -log "%ROOT%\ghidra_headless.log"
)
echo Done. Results in %OUT% ; log in %ROOT%\ghidra_headless.log
pause
