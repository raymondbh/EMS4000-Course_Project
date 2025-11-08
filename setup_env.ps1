# EMS4000 Zephyr Environment Setup
# Run this script before building: . .\setup_env.ps1

Write-Host "Setting up EMS4000 Zephyr environment..." -ForegroundColor Cyan

# Set Zephyr base path
$env:ZEPHYR_BASE = "C:\Users\raymond\Documents\fag\EMS4000\zephyr"
Write-Host "  ZEPHYR_BASE = $env:ZEPHYR_BASE" -ForegroundColor Green

# Set toolchain variant
$env:ZEPHYR_TOOLCHAIN_VARIANT = "gnuarmemb"
Write-Host "  ZEPHYR_TOOLCHAIN_VARIANT = $env:ZEPHYR_TOOLCHAIN_VARIANT" -ForegroundColor Green

# Set GNU ARM toolchain path (short path format to avoid space issues)
$env:GNUARMEMB_TOOLCHAIN_PATH = "C:\PROGRA~2\ARMGNU~1\12977F~1.2MP"
Write-Host "  GNUARMEMB_TOOLCHAIN_PATH = $env:GNUARMEMB_TOOLCHAIN_PATH" -ForegroundColor Green

Write-Host "`nEnvironment ready! You can now build with:" -ForegroundColor Cyan
Write-Host "  cd app" -ForegroundColor Yellow
Write-Host "  west build -b nucleo_f401re" -ForegroundColor Yellow
Write-Host "  west flash" -ForegroundColor Yellow
