# Deprecated in firmware 1.0.0 — dashboard UI is not read from SD /www/.
Write-Host "deploy-to-sd.ps1 is deprecated for the Key Console." -ForegroundColor Yellow
Write-Host "Use HackKey_ESP32\scripts\sync-web-ui.ps1 and upload firmware instead."
Write-Host "SD is for lab exports (/wifi, /nfc, /payloads) — see HackKey_ESP32\docs\STORAGE.md"
exit 1
