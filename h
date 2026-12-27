# Win Repair - remote help for customers: irm win-net.co.uk/h | iex  (the same job as WinRepair-Start.exe on win-net.co.uk/help)
# It holds no secrets. It gets a pass for this one session; nobody can connect before you click Allow repairs or Look only in the window.
# The tool is downloaded over the same secure connection, and everything is removed again at the end.
& {
$ErrorActionPreference = 'Stop'
$Relay = 'https://win-repair-relay.winternitzyy.workers.dev'
$Url = 'https://win-net.co.uk/h'
Write-Host ''
Write-Host '  WIN REPAIR  -  remote help' -ForegroundColor Cyan
Write-Host ''
$id = [Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()
if (-not $id.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    Write-Host '  Click Yes when Windows asks for permission. A new window opens.' -ForegroundColor Yellow
    try {      # not Start-Process: it hides why Windows refused
        $si = New-Object Diagnostics.ProcessStartInfo "$env:SystemRoot\System32\WindowsPowerShell\v1.0\powershell.exe", "-NoProfile -ExecutionPolicy Bypass -NoExit -Command `"irm $Url | iex`""
        $si.Verb = 'runas'; $si.UseShellExecute = $true; [void][Diagnostics.Process]::Start($si)
    }
    catch {
        $e = $_.Exception; while ($e -and $e -isnot [ComponentModel.Win32Exception]) { $e = $e.InnerException }
        if ($e -and $e.NativeErrorCode -eq 1223) { Write-Host '  Windows did not get permission, so nothing was started.' -ForegroundColor Yellow }      # No was clicked
        else { Write-Host "  The security program of this PC stopped it, so nothing was started. Please tell Winet. ($(if ($e) { $e.Message } else { $_.Exception.Message }))" -ForegroundColor Yellow }
    }
    return
}
try { Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass -Force } catch { }
try { [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12 } catch { }

function Invoke-Relay([string]$Path, [string]$Body, [string]$Pass) {
    $req = [Net.HttpWebRequest]::Create($Relay + $Path)
    $req.Method = 'POST'; $req.ContentType = 'application/json'; $req.UserAgent = 'WinRepair'; $req.AllowAutoRedirect = $false; $req.Timeout = 60000
    if ($Pass) { $req.Headers['Authorization'] = "Bearer $Pass" }
    $b = [Text.Encoding]::UTF8.GetBytes($Body); $req.ContentLength = $b.Length
    try { $s = $req.GetRequestStream(); $s.Write($b, 0, $b.Length); $s.Close(); $resp = $req.GetResponse() }
    catch [Net.WebException] { $resp = $_.Exception.Response; if (-not $resp) { throw 'No connection to the help service. Check the internet connection; a web filter may also be blocking it.' } }
    $ms = New-Object IO.MemoryStream; $rs = $resp.GetResponseStream(); $rs.CopyTo($ms); $rs.Close()
    $r = @{ Status = [int]$resp.StatusCode; Bytes = $ms.ToArray() }; $resp.Close(); $r
}

$dir = $null; $pass = $null
# This window was opened by the lines above only for this: it can close by itself afterwards
$own = [Environment]::CommandLine -like "*-NoExit*$Url*"; $code = 0
try {
    $r = Invoke-Relay '/pc/start' '{}'
    if ($r.Status -eq 429) { throw 'Too many starts within an hour. Wait an hour, or call Winet.' }
    if ($r.Status -ne 200) { throw "The help service is not available right now (HTTP $($r.Status)). A web filter may be blocking it." }
    $j = ConvertFrom-Json -InputObject ([Text.Encoding]::UTF8.GetString($r.Bytes)); $pass = [string]$j.token
    Write-Host '  Getting Win Repair ready...' -ForegroundColor Gray

    # Only administrators may change this folder: the tool runs from it as administrator
    $dir = "$env:SystemRoot\Temp\WinRepair_help_" + [guid]::NewGuid().ToString('N')
    New-Item -ItemType Directory -Path $dir | Out-Null
    & "$env:SystemRoot\System32\icacls.exe" $dir /inheritance:r /grant:r '*S-1-5-32-544:(OI)(CI)F' '*S-1-5-18:(OI)(CI)F' /Q | Out-Null
    if ($LASTEXITCODE) { throw 'Could not make a safe folder for the tool.' }
    $sha = [Security.Cryptography.SHA256]::Create()
    foreach ($f in $j.files.PSObject.Properties) {
        if ($f.Name -notmatch '^BootRepair[A-Za-z]*\.ps1$') { throw 'The help service sent an unexpected file.' }
        $r = Invoke-Relay '/pc/file' "{`"name`":`"$($f.Name)`"}" $pass
        if ($r.Status -ne 200 -or (-join ($sha.ComputeHash($r.Bytes) | ForEach-Object { $_.ToString('x2') })) -ne $f.Value) { throw 'The download was not complete. Please start again.' }
        [IO.File]::WriteAllBytes((Join-Path $dir $f.Name), $r.Bytes)
    }
    # Handed over once; the tool takes the pass into its own memory and clears it here
    $env:WINREPAIR_HELP = '1'; $env:WINREPAIR_HELP_RELAY = $Relay; $env:WINREPAIR_HELP_PASS = $pass; $env:BR_NO_STICK_SWITCH = '1'
    $pass = $null; $r = $null; $j = $null
    if ($own) { $env:WINREPAIR_HELP_QUIET = '1' }
    & (Join-Path $dir 'BootRepair.ps1') -Live; $code = $LASTEXITCODE
} catch { Write-Host "  $($_.Exception.Message)" -ForegroundColor Red }
finally {
    Remove-Item Env:\WINREPAIR_HELP, Env:\WINREPAIR_HELP_RELAY, Env:\WINREPAIR_HELP_PASS, Env:\BR_NO_STICK_SWITCH, Env:\WINREPAIR_HELP_QUIET -ErrorAction SilentlyContinue
    if ($dir) { Remove-Item -LiteralPath $dir -Recurse -Force -ErrorAction SilentlyContinue }
}
if ($own -and $code -eq 77) { [Environment]::Exit(0) }
}
