# Runs a process with no visible window, waits, and returns its exit code (the game and the build never take the screen).
# usage: powershell -NoProfile -File hidden.ps1 -Exe <path> -ArgList <string> [-TimeoutSec N] [-Out <file>]
param(
    [Parameter(Mandatory=$true)][string]$Exe,
    [string]$ArgList = "",
    [int]$TimeoutSec = 900,
    [string]$Out = ""
)
$psi = New-Object System.Diagnostics.ProcessStartInfo
$psi.FileName = $Exe
$psi.Arguments = $ArgList
$psi.UseShellExecute = $false
$psi.CreateNoWindow = $true
$psi.WindowStyle = [System.Diagnostics.ProcessWindowStyle]::Hidden
if ($Out -ne "") {
    $psi.RedirectStandardOutput = $true
    $psi.RedirectStandardError = $true
}
$p = [System.Diagnostics.Process]::Start($psi)
if ($Out -ne "") {
    $stdout = $p.StandardOutput.ReadToEndAsync()
    $stderr = $p.StandardError.ReadToEndAsync()
}
if (-not $p.WaitForExit($TimeoutSec * 1000)) {
    try { $p.Kill() } catch {}
    Write-Output "TIMEOUT"
}
if ($Out -ne "") {
    ($stdout.Result + $stderr.Result) | Out-File -Encoding utf8 $Out
}
Write-Output ("EXIT " + $p.ExitCode)
