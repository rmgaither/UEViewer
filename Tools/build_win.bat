@echo off
rem Use BuildTools located near this script when possible.
rem %~dp0 expands to the directory of this batch file (with trailing backslash).

rem Allow disabling the final "pause" from env or CLI:
rem   set UMODEL_NO_PAUSE=1            -> disable pause
rem   Tools\build_win.bat --nowait ... -> disable pause for this invocation
set "NO_PAUSE=0"
if "%1"=="--nowait" (
	shift
	set "NO_PAUSE=1"
)

set "SCRIPT_DIR=%~dp0"

rem Prefer BuildTools located one level up (repo root), then sibling BuildTools, then C:\BuildTools
set "LOCAL_BIN_PARENT=%SCRIPT_DIR%..\BuildTools\bin"
set "LOCAL_BIN_SIB=%SCRIPT_DIR%BuildTools\bin"

if exist "%LOCAL_BIN_PARENT%" (
	set "PATH=%LOCAL_BIN_PARENT%;%PATH%"
) else if exist "%LOCAL_BIN_SIB%" (
	set "PATH=%LOCAL_BIN_SIB%;%PATH%"
) else if exist "C:\BuildTools\bin" (
	rem fallback to legacy location
	set "PATH=C:\BuildTools\bin;%PATH%"
) else (
	echo Warning: BuildTools not found at "%LOCAL_BIN_PARENT%" or "%LOCAL_BIN_SIB%" or "C:\BuildTools\bin".
	echo Make sure Bash/Perl are in PATH or place BuildTools in the repository root or next to this script.
)

rem Run build and capture exit code
bash build.sh %*
set "RET=%ERRORLEVEL%"

echo.
if "%RET%"=="0" (
	echo Build succeeded (exit code %RET%).
) else (
	echo Build failed (exit code %RET%).
)

rem Keep console open unless user requested otherwise
if "%NO_PAUSE%"=="1" goto :end
if defined UMODEL_NO_PAUSE goto :end

echo.
echo Press any key to close this window, or run with --nowait / set UMODEL_NO_PAUSE=1 to skip this pause.
pause >nul

:end
exit /b %RET%