# Packages the game into Saved\StagedBuilds, then checks that the packaged game starts and
# reads the same numbers as the editor. Run Tools\Build.bat first. Takes several minutes.
#
# powershell -ExecutionPolicy Bypass -File Tools\CheckPackage.ps1

$repo = Split-Path $PSScriptRoot -Parent
$project = Join-Path $repo 'Unburied.uproject'
$logs = Join-Path $repo 'Saved\CheckPackage'
$engine = cmd /c "call `"$PSScriptRoot\FindEngine.bat`" && call echo %^UE_ROOT%"
if ($LASTEXITCODE -ne 0) { Write-Host $engine; exit 1 }

& "$engine\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun "-project=$project" -platform=Win64 -clientconfig=Development `
	-build -skipbuildeditor -cook -stage -pak -noP4 -unattended -utf8output | Out-Host
if ($LASTEXITCODE -ne 0) { Write-Host 'FAIL  The game cannot be packaged'; exit 1 }

function Start-Game([string]$Name, [string]$Exe, [string]$Arguments) {
	Remove-Item "$logs\$Name.log" -ErrorAction SilentlyContinue
	$process = Start-Process $Exe -PassThru -WindowStyle Hidden `
		-ArgumentList "$Arguments -nullrhi -nosound -unattended -ExecCmds=quit -abslog=`"$logs\$Name.log`""
	$null = $process.Handle # Without this, Windows PowerShell loses the exit code.
	return $process
}

function Read-Values([string]$Name, $Process) {
	if (-not $Process.WaitForExit(180000)) { $Process.Kill(); Write-Host "FAIL  The $Name game did not close"; exit 1 }
	$line = Select-String -Path "$logs\$Name.log" -Pattern 'Game data: (\{.+)$' | Select-Object -First 1
	if ($Process.ExitCode -ne 0 -or -not $line) { Write-Host "FAIL  The $Name game did not start. See $logs\$Name.log"; exit 1 }
	return $line.Matches[0].Groups[1].Value
}

$null = New-Item -ItemType Directory -Force $logs
$editor = Start-Game 'editor' "$engine\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "`"$project`" -game"
$packaged = Start-Game 'packaged' "$repo\Saved\StagedBuilds\Windows\Unburied\Binaries\Win64\Unburied.exe" ''
$editorValues = Read-Values 'editor' $editor
$packagedValues = Read-Values 'packaged' $packaged

if ($editorValues -ne $packagedValues) {
	Write-Host "FAIL  The packaged game reads other numbers than the editor`neditor:   $editorValues`npackaged: $packagedValues"
	exit 1
}
Write-Host 'PASS  The packaged game reads the same numbers as the editor'
