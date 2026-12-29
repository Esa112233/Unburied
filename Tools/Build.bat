@echo off
rem Compiles the project for the editor. Returns an error code if that fails.
setlocal
call "%~dp0FindEngine.bat" || exit /b 1
for %%I in ("%~dp0..\Unburied.uproject") do set "PROJECT=%%~fI"

call "%UE_ROOT%\Engine\Build\BatchFiles\Build.bat" UnburiedEditor Win64 Development -Project="%PROJECT%" -WaitMutex %*
exit /b %ERRORLEVEL%
