# Performance tour: one CSV profile per scenario at 1920x1080, off-screen and hidden, each summarised by csvstats.py.
# usage: powershell -NoProfile -File Tools/perf/perf.ps1 [-Only <scenario>] [-OutDir <dir>] [-Engine <UE root>]
# Scenarios: menu, ash_run, ash_hops, veil_run, cath_walk, dawn_fight. Results: <OutDir>/perf_<name>.csv and log_<name>.log.
param(
    [string]$Only = "",
    [string]$OutDir = (Join-Path $env:TEMP "dbd_perf"),
    [string]$Engine = "C:\UE_5.8.0"
)
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$repo = Resolve-Path (Join-Path $here "..\..")
$project = Join-Path $repo "Dawn_Beyond_Death"
$csvDir = Join-Path $project "Saved\Profiling\CSV"
$editor = Join-Path $Engine "Engine\Binaries\Win64\UnrealEditor.exe"
$uproject = "`"" + (Join-Path $project "Dawn_Beyond_Death.uproject") + "`""
New-Item -ItemType Directory -Force $OutDir | Out-Null

# Turn the camera every few seconds so a run sees the region from all sides.
function Look-Around($t0, $t1) { $o = @(); $yaw = 90; for ($t = $t0; $t -lt $t1; $t += 4) { $o += "${t}:look=$yaw,-6,350"; $yaw = ($yaw + 70) % 360 }; return $o -join ";" }

# (Each step string is in parentheses: PowerShell's comma binds tighter than +.)
$scenarios = [ordered]@{
  "menu"       = @("/Game/Maps/Lvl_MainMenu", "6:exec=csvprofile_start;36:exec=csvprofile_stop;38:quit")
  "ash_run"    = @("/Game/Maps/Regions/Lvl_AshenRise", ("12:exec=csvprofile_start;12.5:key=LeftShift,45;12.6:key=W,45;" + (Look-Around 14 56) + ";58:exec=csvprofile_stop;60:quit"))
  "ash_hops"   = @("/Game/Maps/Regions/Lvl_AshenRise", "12:exec=csvprofile_start;14:tp=-13,-1100,90;20:tp=-30,-500,90;26:tp=20,100,90;32:tp=35,700,90;38:tp=-2,1250,90;44:exec=csvprofile_stop;46:quit")
  "veil_run"   = @("/Game/Maps/Regions/Lvl_Veilwood", ("8:exec=csvprofile_start;8.5:key=LeftShift,45;8.6:key=W,45;" + (Look-Around 10 52) + ";54:exec=csvprofile_stop;56:quit"))
  "cath_walk"  = @("/Game/Maps/Regions/Lvl_CathedralOfSilence", ("8:exec=csvprofile_start;8.5:key=LeftShift,40;8.6:key=W,40;" + (Look-Around 10 48) + ";50:exec=csvprofile_stop;52:quit"))
  "dawn_fight" = @("/Game/Maps/Regions/Lvl_BreakingDawn", "2:tp=1590,490,30;5:exec=csvprofile_start;6:unlock=beam,lightstep,sanctum;8:botduel=50;58:bossdmg=0.34;80:exec=csvprofile_stop;82:quit")
}
foreach ($name in $scenarios.Keys) {
  if ($Only -and $name -ne $Only) { continue }
  $map, $steps = $scenarios[$name]
  Get-ChildItem $csvDir -Filter *.csv -ErrorAction SilentlyContinue | Remove-Item
  $gameArgs = "$uproject $map -game -RenderOffScreen -ResX=1920 -ResY=1080 -nosound -log -nocursor -unattended -nosplash `"-DBDTest=$steps`""
  & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $here "hidden.ps1") -Exe $editor -ArgList $gameArgs -TimeoutSec 240 | Out-Null
  Copy-Item (Join-Path $project "Saved\Logs\Dawn_Beyond_Death.log") (Join-Path $OutDir "log_$name.log") -Force -ErrorAction SilentlyContinue
  $csv = Get-ChildItem $csvDir -Filter *.csv -ErrorAction SilentlyContinue | Sort-Object LastWriteTime | Select-Object -Last 1
  if ($csv) {
    $dest = Join-Path $OutDir "perf_$name.csv"
    Copy-Item $csv.FullName $dest -Force
    & py -3 (Join-Path $here "csvstats.py") $dest $name
  } else { "== ${name}: no CSV" }
}
