@echo off
rem Runs every automated test whose name starts with Unburied, without opening a window.
rem Returns an error code if a test fails, or if no test ran. Run Tools\Build.bat first.
rem Anything you add after Test.bat is passed on to Unreal.
setlocal
call "%~dp0FindEngine.bat" || exit /b 1
for %%I in ("%~dp0..\Unburied.uproject") do set "PROJECT=%%~fI"

"%UE_ROOT%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJECT%" -ExecCmds="Automation RunTests StartsWith:Unburied; Quit" -unattended -nullrhi -nosound -nosplash -nopause -stdout -FullStdOutLogOutput %*
set "RESULT=%ERRORLEVEL%"

echo.
if "%RESULT%"=="0" (echo TESTS PASSED) else (echo TESTS FAILED with error code %RESULT%)
exit /b %RESULT%
