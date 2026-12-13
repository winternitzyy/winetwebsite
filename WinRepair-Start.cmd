@echo off
rem Win Repair - remote help by Winet (https://win-net.co.uk/help). Needs a one-time code from Winet.
rem help.txt asks Windows for permission itself and then opens its own window.
title Win Repair
cd /d "%SystemRoot%\System32"
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -Command "[Net.ServicePointManager]::SecurityProtocol = 'Tls12'; try { $t = Invoke-RestMethod 'https://win-net.co.uk/help.txt' -ErrorAction Stop } catch { Write-Host '  Could not reach win-net.co.uk. Check the internet connection, or call Winet.' -ForegroundColor Red; exit }; Invoke-Expression $t"
echo.
"%SystemRoot%\System32\timeout.exe" /t 20
