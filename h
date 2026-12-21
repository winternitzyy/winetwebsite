# Win Repair - remote help for customers: irm win-net.co.uk/h | iex  (the same job as WinRepair-Start.exe on win-net.co.uk/help)
# It holds no secrets. It only works with a one-time code from Winet: the code is swapped for a pass for this one session,
# the tool is downloaded over the same secure connection, and everything is removed again at the end.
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
    try { Start-Process "$env:SystemRoot\System32\WindowsPowerShell\v1.0\powershell.exe" -Verb RunAs -ArgumentList "-NoProfile -ExecutionPolicy Bypass -NoExit -Command `"irm $Url | iex`"" }
    catch { Write-Host '  Windows did not get permission, so nothing was started.' -ForegroundColor Yellow }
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
try {
    Write-Host '  Only carry on if Winet has just given you a code.' -ForegroundColor Yellow
    Write-Host '  Never use a code from somebody who called you unexpectedly.' -ForegroundColor Yellow
    Write-Host ''
    for ($try = 1; $try -le 4 -and -not $pass; $try++) {
        $code = (Read-Host '  Enter your 8-digit code') -replace '\D', ''
        if ($code.Length -ne 8) { Write-Host '  The code has 8 digits, for example 4827-1935.' -ForegroundColor Yellow; continue }
        $r = Invoke-Relay '/pc/join' "{`"code`":`"$code`"}"
        if ($r.Status -eq 200) { $j = ConvertFrom-Json -InputObject ([Text.Encoding]::UTF8.GetString($r.Bytes)); $pass = [string]$j.token }
        elseif ($r.Status -eq 403) { Write-Host '  That code is not right, was used already or has run out. Check it, or ask for a new one.' -ForegroundColor Yellow }
        elseif ($r.Status -eq 429) { throw 'Too many wrong codes. Wait an hour, or call Winet.' }
        else { throw "The help service is not available right now (HTTP $($r.Status)). A web filter may be blocking it." }
    }
    if (-not $pass) { Write-Host '  No valid code was entered. Nothing was started.' -ForegroundColor Yellow; return }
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
        if ($r.Status -ne 200 -or (-join ($sha.ComputeHash($r.Bytes) | ForEach-Object { $_.ToString('x2') })) -ne $f.Value) { throw 'The download was not complete. Ask for a new code and try again.' }
        [IO.File]::WriteAllBytes((Join-Path $dir $f.Name), $r.Bytes)
    }
    # Handed over once; the tool takes the pass into its own memory and clears it here
    $env:WINREPAIR_HELP = '1'; $env:WINREPAIR_HELP_RELAY = $Relay; $env:WINREPAIR_HELP_PASS = $pass; $env:BR_NO_STICK_SWITCH = '1'
    $pass = $null; $r = $null; $j = $null
    & (Join-Path $dir 'BootRepair.ps1') -Live
} catch { Write-Host "  $($_.Exception.Message)" -ForegroundColor Red }
finally {
    Remove-Item Env:\WINREPAIR_HELP, Env:\WINREPAIR_HELP_RELAY, Env:\WINREPAIR_HELP_PASS, Env:\BR_NO_STICK_SWITCH -ErrorAction SilentlyContinue
    if ($dir) { Remove-Item -LiteralPath $dir -Recurse -Force -ErrorAction SilentlyContinue }
}
}
