# SPDX-License-Identifier: GPL-3.0-or-later
<#
.SYNOPSIS
  The race smoke of scripts/smoke_gtr2_wine.sh, run natively on Windows - no Wine, no Xvfb.

.DESCRIPTION
  Same flags, same case lists (quick / normal / full), same measurements and the same PASS/FAIL
  criteria as the Wine smoke, so a native run reads line for line like one here:

      [PASS] donington_viper track=3Donington rc=124 begin=1 perf=27 crash-track=4 ...
      result pass=3 fail=0 total=3 elapsed_s=150

  For each case it writes autotest.txt into the run dir, starts rfpc.exe with a time budget, reads
  run/log.txt and applies the Wine smoke's rules:
      FAIL if begin<1 || perf<1 || player-crash>0 || crash-track>=25 || nan-pose>0
            || "Track not loaded" / "autotest: ... not found" || green<1 || ai_path<2000 || player_path<20

  Exit code: 0 every case passed, 1 at least one failed, 2 a usage error.

  Flags kept for parity with the Wine smoke and accepted as no-ops here (Windows has no Wine, Xvfb,
  nice or ionice; the OS schedules the process): --wine, --display, --nice, --ionice.

  --mode      quick | normal | full (default normal), the same case lists as smoke_gtr2_wine.sh
  --tracks    comma-separated track names from this mode's list; an unknown name is an error
  --root      the GTR2 installation (read-only); omitted, rfpc.exe finds it itself (GameRoot/autodetect)
  --dist      the extracted package holding rfpc.exe
              (default: <this script>/../dist/open-gtr2-win64-msvc)
  --timeout   seconds a case may run (default 150); a case that reaches it is reported rc=124
  --jobs      cases at once (default 1); above 1 each case gets its own run dir, as the Wine smoke

  Logs go to $env:LOGDIR if set, else <dist>\smoke-logs: the summary, each case's stdout/stderr and
  keylines, and the game's own run/log.txt (rfpc keeps the previous three as log_1..log_3.txt).

.EXAMPLE
  pwsh -File scripts/smoke_windows.ps1 --mode quick --root "C:\Games\GTR2Steam" --dist "D:\pkg\open-gtr2-win64-msvc"
.EXAMPLE
  pwsh -File scripts/smoke_windows.ps1 --mode full --tracks 3Monza,4Zhuhai --timeout 300
#>

$CRASH_LOOP = 25   # a crash-track relocation count at/above this is a degenerate loop, not racing

function Show-Usage {
    @'
Usage: smoke_windows.ps1 [--mode quick|normal|full] [--tracks T1,T2,...] [--root PATH] [--dist DIR]
                          [--jobs N] [--timeout S] [--wine PATH] [--display :N] [--nice N] [--ionice N]
  --mode       quick | normal | full (default normal), the same case lists as smoke_gtr2_wine.sh
  --tracks     comma-separated track names from this mode's list; an unknown name is an error
  --root       the GTR2 installation (read-only); omitted, rfpc.exe finds it itself
  --dist       the extracted package holding rfpc.exe
               (default: <script dir>/../dist/open-gtr2-win64-msvc)
  --timeout    seconds a case may run (default 150); a case that reaches it is reported rc=124
  --jobs       cases at once (default 1); above 1 each case gets its own run dir, as the Wine smoke
  --wine, --display, --nice, --ionice   accepted for parity with the Wine smoke, no-op on Windows
  -h, --help   this text
'@ | ForEach-Object { [Console]::Out.WriteLine($_) }
}

function Fail([string]$Msg) {
    [Console]::Error.WriteLine($Msg)
    exit 2
}

# The log's numbers are written with '.' whatever the machine's culture: parse them that way.
function Num([string]$S) {
    return [double]::Parse($S, [Globalization.CultureInfo]::InvariantCulture)
}

# ---- arguments, in the Wine smoke's --flag value form ----
$mode = 'normal'
$tracks = ''
$root = ''
$dist = ''
$timeout = '150'
$jobs = '1'
$i = 0
while ($i -lt $args.Count) {
    $a = [string]$args[$i]
    $i++
    if ($a -in @('--mode', '--tracks', '--root', '--dist', '--timeout', '--jobs',
                 '--wine', '--display', '--nice', '--ionice')) {
        if ($i -ge $args.Count) { Fail "missing value for $a" }
        $v = [string]$args[$i]
        $i++
        switch ($a) {
            '--mode'    { $mode = $v }
            '--tracks'  { $tracks = $v }
            '--root'    { $root = $v }
            '--dist'    { $dist = $v }
            '--timeout' { $timeout = $v }
            '--jobs'    { $jobs = $v }
            '--wine'    { Write-Output "note: --wine is a no-op on native Windows" }
            '--display' { Write-Output "note: --display is a no-op on native Windows (rfpc opens its own window)" }
            '--nice'    { Write-Output "note: --nice is a no-op on Windows (no nice; the OS schedules)" }
            '--ionice'  { Write-Output "note: --ionice is a no-op on Windows (no ionice)" }
        }
    } elseif ($a -eq '-h' -or $a -eq '--help') {
        Show-Usage
        exit 0
    } else {
        Fail "unknown arg: $a"
    }
}

$timeoutN = 0
if (-not [int]::TryParse($timeout, [ref]$timeoutN) -or $timeoutN -lt 1) { Fail "invalid --timeout: $timeout (need >= 1 seconds)" }
$jobsN = 0
if (-not [int]::TryParse($jobs, [ref]$jobsN) -or $jobsN -lt 1) { Fail "invalid --jobs: $jobs (need >= 1)" }

# ---- the case lists, identical to smoke_gtr2_wine.sh ----
switch ($mode) {
    'quick'   { $CASES = @('3Donington|03004_GT_VIPER.car|donington_viper') }
    'normal'  { $CASES = @(
        '3Donington|03004_GT_VIPER.car|donington_viper',
        '3Barcelona|04142_G2_BMW_M3GTR.car|barcelona_bmw',
        '4Dubai|04121_NG3_PORSCHE_996CUP.car|dubai_porsche') }
    'full'    { $CASES = @(
        '3Anderstorp|03004_GT_VIPER.car|3anderstorp', 'SAnderstorp|03004_GT_VIPER.car|sanderstorp',
        '3Barcelona|03004_GT_VIPER.car|3barcelona', 'NBarcelona|03004_GT_VIPER.car|nbarcelona',
        '3Brno|03004_GT_VIPER.car|3brno', '4Brno|03004_GT_VIPER.car|4brno',
        '3Donington|03004_GT_VIPER.car|3donington', '4Donington|03004_GT_VIPER.car|4donington',
        'nDonington|03004_GT_VIPER.car|ndonington',
        '4Dubai|03004_GT_VIPER.car|4dubai', 'CDubai|03004_GT_VIPER.car|cdubai',
        'IDubai|03004_GT_VIPER.car|idubai', 'NDubai|03004_GT_VIPER.car|ndubai',
        '3Enna|03004_GT_VIPER.car|3enna', '3Estoril|03004_GT_VIPER.car|3estoril',
        'GPHockenheim|03004_GT_VIPER.car|gphockenheim', 'NTHockenheim|03004_GT_VIPER.car|nthockenheim',
        'SHHockenheim|03004_GT_VIPER.car|shhockenheim',
        '4Imol|03004_GT_VIPER.car|4imol',
        '3Magny|03004_GT_VIPER.car|3magny', '4Magny|03004_GT_VIPER.car|4magny',
        'NTMagny|03004_GT_VIPER.car|ntmagny',
        '3Monza|03004_GT_VIPER.car|3monza', '4Monza|03004_GT_VIPER.car|4monza',
        'JNMonza|03004_GT_VIPER.car|jnmonza',
        '3Oschersleben|03004_GT_VIPER.car|3oschersleben',
        '4Oschersleben|03004_GT_VIPER.car|4oschersleben',
        '4BOschersleben|03004_GT_VIPER.car|4boschersleben',
        '3Spa|03004_GT_VIPER.car|3spa', '4Spa|03004_GT_VIPER.car|4spa',
        '4GPValencia|03004_GT_VIPER.car|4gpvalencia', '4NAValencia|03004_GT_VIPER.car|4navalencia',
        '4NGValencia|03004_GT_VIPER.car|4ngvalencia',
        '4Zhuhai|03004_GT_VIPER.car|4zhuhai') }
    default { Fail "invalid --mode: $mode" }
}

# --tracks: keep only the named tracks of this mode's list; an unknown name is an error (as the shell)
if ($tracks) {
    $wants = @($tracks -split ',' | ForEach-Object { $_.Trim() } | Where-Object { $_ })
    $filtered = @()
    $missing = @()
    foreach ($want in $wants) {
        $found = $false
        foreach ($c in $CASES) {
            if ((($c -split '\|')[0]) -eq $want) { $filtered += $c; $found = $true }
        }
        if (-not $found) { $missing += $want }
    }
    if ($missing.Count -gt 0) {
        [Console]::Error.WriteLine("unknown --tracks value(s) not in the $mode case list: $($missing -join ' ')")
        [Console]::Error.WriteLine("(the 34-track pool is --mode full; run e.g. --mode full --tracks <names> for targeted coverage)")
        exit 2
    }
    $CASES = @($filtered)
}

# ---- where things are: nothing machine-specific, everything is a flag or beside this script ----
$REPO_DIR = [System.IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
if (-not $dist) { $dist = Join-Path $REPO_DIR 'dist/open-gtr2-win64-msvc' }
$Dist = [System.IO.Path]::GetFullPath($dist)
$LogDir = $env:LOGDIR
if (-not $LogDir) { $LogDir = Join-Path $Dist 'smoke-logs' }
$LogDir = [System.IO.Path]::GetFullPath($LogDir)

$exe = Join-Path $Dist 'rfpc.exe'
if (-not (Test-Path $exe)) { Fail "dist not found: $Dist (no rfpc.exe - pass --dist, or extract a package there)" }
if ($root -and -not (Test-Path $root)) { Fail "root not found: $root" }

New-Item -ItemType Directory -Force -Path $LogDir | Out-Null
$RunDir = Join-Path $Dist 'run'
New-Item -ItemType Directory -Force -Path $RunDir | Out-Null
$Summary = Join-Path $LogDir "gtr2_smoke_${mode}_summary.txt"
Set-Content -Path $Summary -Value ''
$total = $CASES.Count
$parallel = ($jobsN -gt 1 -and $total -gt 1)
Write-Output ("mode=$mode jobs=$jobsN nice=10 ionice=3 cases=$total root=$root") | Tee-Object -FilePath $Summary -Append

function Quote([string]$S) {
    if ($S -match '[ "]') { return '"' + ($S -replace '"', '\"') + '"' }
    return $S
}

# Start one case: write its autotest, start rfpc.exe, and return everything Finish-Case needs.
# Split from the waiting so --jobs can run several at once, as the Wine smoke does.
function Start-Case([int]$Index, [string]$Track, [string]$Veh, [string]$Name) {
    $rundir = $RunDir
    $extra = @()
    if ($parallel) {
        # Each concurrent case needs its own run dir: autotest.txt and log.txt are per run.
        $rundir = Join-Path $RunDir $Name
        New-Item -ItemType Directory -Force -Path $rundir | Out-Null
        $extra = @('--run', "run/$Name")
        # The MSVC build cannot compile shaders at runtime: seed the shipped SPIR-V cache, or a fresh
        # run dir would render nothing (the Wine smoke does the same).
        $seedSrc = Join-Path $RunDir 'cache/spirv'
        $seedDst = Join-Path $rundir 'cache/spirv'
        if ((Test-Path $seedSrc) -and -not (Test-Path $seedDst)) {
            New-Item -ItemType Directory -Force -Path (Split-Path $seedDst) | Out-Null
            Copy-Item -Recurse -Force $seedSrc $seedDst
        }
    }
    # The same autotest as smoke_gtr2_wine.sh: a race the AI drives, carlog for the K5 movement checks.
    Set-Content -Path (Join-Path $rundir 'autotest.txt') -Encoding ascii -Value @(
        "track=$Track", "veh=$Veh", "race", "drive", "cmd=Toggle_AI_Control@20", "carlog")

    $logfile = Join-Path $rundir 'log.txt'
    if (Test-Path $logfile) { Remove-Item -Force $logfile }

    $argList = @()
    if ($root) { $argList += @('--root', (Quote $root)) }
    foreach ($e in $extra) { $argList += (Quote $e) }
    $argList += @('--loglevel', '2')

    $ctx = @{
        index = $Index; track = $Track; veh = $Veh; name = $Name
        logfile = $logfile; t0 = Get-Date; proc = $null; rc = 127
    }
    try {
        $ctx.proc = Start-Process -FilePath $exe -ArgumentList $argList -WorkingDirectory $Dist -PassThru `
            -RedirectStandardOutput (Join-Path $LogDir "rfpc_gtr2_$Name.stdout") `
            -RedirectStandardError (Join-Path $LogDir "rfpc_gtr2_$Name.stderr")
    } catch {
        [Console]::Error.WriteLine("could not start $exe : $($_.Exception.Message)")
    }
    return $ctx
}

# Wait for a case (the Wine smoke's timeout: ask first, a closed window flushes log.txt), then measure it.
function Finish-Case($ctx) {
    $p = $ctx.proc
    if ($p) {
        if ($p.WaitForExit($timeoutN * 1000)) {
            $ctx.rc = $p.ExitCode
        } else {
            try { $p.CloseMainWindow() | Out-Null } catch { }
            if (-not $p.WaitForExit(5000)) { try { $p.Kill() } catch { }; $p.WaitForExit(5000) | Out-Null }
            $ctx.rc = 124
        }
    }
    $dt = [int]((Get-Date) - $ctx.t0).TotalSeconds

    $begin = 0; $perf = 0; $crash = 0; $pcrash = 0; $nan = 0; $green = 0; $aiLap = 0
    $notfound = $null; $meshes = $null
    $px = @{}; $pz = @{}; $pd = @{}
    $ppx = 0.0; $ppz = 0.0; $haveP = $false; $playerPath = 0.0
    $lines = @()
    if (Test-Path $ctx.logfile) { $lines = [System.IO.File]::ReadAllLines($ctx.logfile) }
    foreach ($raw in $lines) {
        $l = $raw
        if ($l.IndexOf('session: Race begins') -ge 0) { $begin++ }
        if ($l.IndexOf('perf drive') -ge 0) { $perf++ }
        if ($l.IndexOf('why=crash-track') -ge 0) {
            $crash++
            if ($l.IndexOf(' player ') -ge 0) { $pcrash++ }
        }
        if ($l.IndexOf('why=nan-pose') -ge 0) { $nan++ }
        if ($l.StartsWith('green:')) { $green++ }
        if ($null -eq $notfound -and ($l.IndexOf('Track not loaded') -ge 0 -or
            ($l.IndexOf('autotest:') -ge 0 -and $l.IndexOf('not found') -ge 0))) { $notfound = $l }
        if ($l.IndexOf('track: ') -ge 0 -and $l.IndexOf('meshes') -ge 0) { $meshes = $l }
        if ($l.StartsWith('carlog:')) {
            if ($l -match ' lap (\d+)$') { $n = [int]$Matches[1]; if ($n -gt $aiLap) { $aiLap = $n } }
            $f = $l.Trim() -split '\s+'
            if ($f.Count -gt 10 -and $f[3] -eq 'car') {
                $id = $f[4]
                try { $x = Num $f[8]; $z = Num $f[10] } catch { continue }
                if ($id -eq '-1') {
                    if ($haveP) { $dx = $x - $ppx; $dz = $z - $ppz; $playerPath += [Math]::Sqrt($dx * $dx + $dz * $dz) }
                    $ppx = $x; $ppz = $z; $haveP = $true
                } else {
                    if (-not $pd.ContainsKey($id)) { $pd[$id] = 0.0 }
                    if ($px.ContainsKey($id)) {
                        $dx = $x - $px[$id]; $dz = $z - $pz[$id]
                        $pd[$id] = $pd[$id] + [Math]::Sqrt($dx * $dx + $dz * $dz)
                    }
                    $px[$id] = $x; $pz[$id] = $z
                }
            }
        }
    }
    $aiPath = 0.0
    foreach ($v in $pd.Values) { if ($v -gt $aiPath) { $aiPath = $v } }
    # the shell prints these through awk's "%d": truncate, do not round
    $aiPathI = [int][Math]::Truncate($aiPath)
    $playerPathI = [int][Math]::Truncate($playerPath)

    $status = 'PASS'
    if ($begin -lt 1 -or $perf -lt 1 -or $pcrash -gt 0 -or $crash -ge $CRASH_LOOP -or $nan -gt 0 -or $notfound) {
        $status = 'FAIL'
    }
    if ($green -lt 1 -or $aiPathI -lt 2000 -or $playerPathI -lt 20) { $status = 'FAIL' }

    $detail = ('[{0}] {1} track={2} rc={3} begin={4} perf={5} crash-track={6} player-crash={7} nan-pose={8} ' +
               'green={9} ai_lap_max={10} ai_path={11} player_path={12} dt={13}s') -f `
        $status, $ctx.name, $ctx.track, $ctx.rc, $begin, $perf, $crash, $pcrash, $nan, $green, $aiLap, $aiPathI, $playerPathI, $dt

    # the Wine smoke's keylines: the header plus its first 8 interesting lines, numbered
    $pat = 'Track not loaded|autotest:.*not found|session: Race begins|perf drive|track: .*meshes|why=crash-track|why=nan-pose'
    $kl = @("# $($ctx.name) $($ctx.track) $($ctx.veh) rc=$($ctx.rc) begin=$begin perf=$perf crash-track=$crash nan-pose=$nan")
    $kept = 0
    for ($k = 0; $k -lt $lines.Count -and $kept -lt 8; $k++) {
        if ($lines[$k] -match $pat) { $kl += "$($k + 1):$($lines[$k])"; $kept++ }
    }
    Set-Content -Path (Join-Path $LogDir "gtr2_$($ctx.name)_keylines.txt") -Value $kl

    return @{ status = $status; detail = $detail; notfound = $notfound; meshes = $meshes }
}

# ---- run: a wave of --jobs cases at a time (the shell's rolling pool, in waves) ----
$start = Get-Date
$results = @{}
if ($parallel) {
    for ($w = 0; $w -lt $total; $w += $jobsN) {
        $end = [Math]::Min($w + $jobsN - 1, $total - 1)
        $wave = @()
        for ($k = $w; $k -le $end; $k++) {
            $f = ($CASES[$k] -split '\|')
            # Assign first, then append: `,@(Start-Case ...)` would store a one-element ARRAY as the
            # element, and Finish-Case would see an array without .proc/.rc (it reported rc=127).
            $ctx = Start-Case $k $f[0] $f[1] $f[2]
            $wave += $ctx
        }
        foreach ($ctx in $wave) { $results[[int]$ctx.index] = Finish-Case $ctx }
    }
} else {
    for ($k = 0; $k -lt $total; $k++) {
        $f = ($CASES[$k] -split '\|')
        $results[$k] = Finish-Case (Start-Case $k $f[0] $f[1] $f[2])
    }
}

$pass = 0; $fail = 0
for ($k = 0; $k -lt $total; $k++) {
    $r = $results[$k]
    if ($null -eq $r) { continue }
    Write-Output $r.detail | Tee-Object -FilePath $Summary -Append
    if ($r.notfound) { Write-Output "  $($r.notfound)" | Tee-Object -FilePath $Summary -Append }
    if ($r.meshes) { Write-Output "  $($r.meshes)" | Tee-Object -FilePath $Summary -Append }
    if ($r.status -eq 'PASS') { $pass++ } else { $fail++ }
}
$elapsed = [int]((Get-Date) - $start).TotalSeconds
Write-Output ("result pass=$pass fail=$fail total=$total elapsed_s=$elapsed") | Tee-Object -FilePath $Summary -Append
if ($fail -eq 0) { exit 0 } else { exit 1 }
