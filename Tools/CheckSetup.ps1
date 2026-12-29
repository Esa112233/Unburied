# Checks the "Done when" lines of issue #1 on a fresh copy from GitHub:
#   1. the fresh copy builds with Tools\Build.bat
#   2. Tools\Test.bat passes, and returns an error code when the sample test is made to fail
#   3. Git LFS lists every .uasset and .umap file
# Only pushed commits are checked. Takes a few minutes, because it builds from nothing.
#
# powershell -ExecutionPolicy Bypass -File Tools\CheckSetup.ps1 [-Source <url or folder>] [-Branch <name>]
param([string]$Source, [string]$Branch)

$repo = Split-Path $PSScriptRoot -Parent
if (-not $Source) { $Source = git -C $repo remote get-url origin }
if (-not $Branch) { $Branch = git -C $repo branch --show-current }
$copy = Join-Path $env:TEMP ('Unburied-' + [guid]::NewGuid().ToString('N').Substring(0, 8))
$script:problems = 0

function Write-Check([bool]$Passed, [string]$Name) {
	if ($Passed) { Write-Host "PASS  $Name" } else { Write-Host "FAIL  $Name"; $script:problems++ }
}

function Start-Test([string]$Name, [string]$Arguments) {
	$process = Start-Process cmd.exe -PassThru -NoNewWindow `
		-ArgumentList "/c Tools\Test.bat $Arguments -abslog=`"$copy\Saved\$Name.log`"" `
		-WorkingDirectory $copy -RedirectStandardOutput "$copy\Saved\$Name.out"
	$null = $process.Handle # Without this, Windows PowerShell loses the exit code.
	return $process
}

git clone --quiet --branch $Branch $Source $copy
if ($LASTEXITCODE -ne 0) { Write-Host 'FAIL  Could not copy the repository'; exit 1 }

try {
	$assets = @(git -C $copy ls-files '*.uasset' '*.umap')
	$inLfs = @(git -C $copy lfs ls-files --name-only)
	$missing = @($assets | Where-Object { $inLfs -notcontains $_ })
	Write-Check ($missing.Count -eq 0) "Git LFS lists every asset ($($assets.Count) in the repository) $missing"
	$tracked = @(git -C $copy check-attr filter -- 'Content/New.uasset' 'Content/New.umap' | Where-Object { $_ -match 'filter: lfs$' })
	Write-Check ($tracked.Count -eq 2) 'Git LFS will track new .uasset and .umap files'

	& "$copy\Tools\Build.bat" | Out-Host
	$built = $LASTEXITCODE -eq 0
	Write-Check $built 'A fresh copy builds'

	if ($built) {
		$null = New-Item -ItemType Directory -Force "$copy\Saved"
		$good = Start-Test 'Pass' ''
		# Each run needs about 2 GB, so they only run side by side when there is room.
		if ((Get-CimInstance Win32_OperatingSystem).FreePhysicalMemory -lt 5MB) { $good.WaitForExit() }
		$bad = Start-Test 'Fail' '-FailSampleTest'
		$good.WaitForExit(); $bad.WaitForExit()
		$ranGood = Select-String -Quiet -Path "$copy\Saved\Pass.out" -SimpleMatch 'Result={Success} Name={Sample}'
		$ranBad = Select-String -Quiet -Path "$copy\Saved\Fail.out" -SimpleMatch 'Result={Fail} Name={Sample}'
		Write-Check ($ranGood -and $good.ExitCode -eq 0) "Test.bat runs the sample test (exit code $($good.ExitCode))"
		Write-Check ($ranBad -and $bad.ExitCode -ne 0) "Test.bat returns an error code when the test fails (exit code $($bad.ExitCode))"
	}
}
finally {
	Remove-Item -Recurse -Force $copy
}

if ($problems) { Write-Host "$problems check(s) failed"; exit 1 }
Write-Host 'All checks passed'
