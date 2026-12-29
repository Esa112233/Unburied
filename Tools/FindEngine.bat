@echo off
rem Sets UE_ROOT to the engine version named in Unburied.uproject.
rem Set UE_ROOT yourself first to use an engine in another place.
if defined UE_ROOT goto check

set "UE_VERSION="
for /f tokens^=4^ delims^=^" %%A in ('findstr /c:"EngineAssociation" "%~dp0..\Unburied.uproject"') do set "UE_VERSION=%%A"
for /f "tokens=2,*" %%A in ('reg query "HKLM\SOFTWARE\EpicGames\Unreal Engine\%UE_VERSION%" /v InstalledDirectory 2^>nul ^| findstr InstalledDirectory') do set "UE_ROOT=%%B"
if not defined UE_ROOT (
	echo ERROR: Unreal Engine %UE_VERSION% was not found. Install it from the Epic Games Launcher, or set UE_ROOT to its folder.
	exit /b 1
)

:check
if not exist "%UE_ROOT%\Engine\Build\BatchFiles\Build.bat" (
	echo ERROR: "%UE_ROOT%" is not an Unreal Engine folder.
	exit /b 1
)
exit /b 0
