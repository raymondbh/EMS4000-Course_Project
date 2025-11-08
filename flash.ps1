# Quick Build and Flash Script
# Usage: .\flash.ps1

param(
    [switch]$Rebuild
)

$ZEPHYR_BASE = "C:\Users\raymond\Documents\fag\EMS4000\zephyrproject\zephyr"
$env:ZEPHYR_BASE = $ZEPHYR_BASE

Write-Host "=== EMS4000 Quick Flash ===" -ForegroundColor Cyan

Push-Location "C:\Users\raymond\Documents\fag\EMS4000\zephyrproject"

try {
    if ($Rebuild) {
        Write-Host "Clean build..." -ForegroundColor Yellow
        west build -t pristine
        west build -b nucleo_f401re ..\Project\zephyr-app
    } else {
        Write-Host "Incremental build..." -ForegroundColor Yellow
        west build -b nucleo_f401re ..\Project\zephyr-app
    }
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "`nFlashing to board..." -ForegroundColor Green
        west flash -d build
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host "`n✓ Flash complete! Connect to serial monitor to view output." -ForegroundColor Green
        }
    }
}
finally {
    Pop-Location
}
