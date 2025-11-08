# EMS4000 Sensor Project - Build Script
# This script builds the Zephyr application using the existing Zephyr installation

param(
    [string]$Action = "build"  # build, flash, clean, menuconfig
)

# Configuration
$ZEPHYR_BASE = "C:\Users\raymond\Documents\fag\EMS4000\zephyrproject\zephyr"
$PROJECT_DIR = $PSScriptRoot
$APP_DIR = Join-Path $PROJECT_DIR "zephyr-app"
$BOARD = "nucleo_f401re"

# Set environment variable
$env:ZEPHYR_BASE = $ZEPHYR_BASE

Write-Host "=====================================" -ForegroundColor Cyan
Write-Host "EMS4000 Zephyr Build Script" -ForegroundColor Cyan
Write-Host "=====================================" -ForegroundColor Cyan
Write-Host "Zephyr Base: $ZEPHYR_BASE" -ForegroundColor Yellow
Write-Host "App Dir:     $APP_DIR" -ForegroundColor Yellow
Write-Host "Board:       $BOARD" -ForegroundColor Yellow
Write-Host "Action:      $Action" -ForegroundColor Yellow
Write-Host "=====================================" -ForegroundColor Cyan
Write-Host ""

# Change to zephyr project directory
Push-Location "C:\Users\raymond\Documents\fag\EMS4000\zephyrproject"

try {
    switch ($Action.ToLower()) {
        "build" {
            Write-Host "Building application..." -ForegroundColor Green
            west build -b $BOARD $APP_DIR
        }
        "flash" {
            Write-Host "Flashing to board..." -ForegroundColor Green
            west flash -d build
        }
        "clean" {
            Write-Host "Cleaning build..." -ForegroundColor Green
            west build -t clean
        }
        "pristine" {
            Write-Host "Pristine build (clean all)..." -ForegroundColor Green
            west build -t pristine
        }
        "menuconfig" {
            Write-Host "Opening menuconfig..." -ForegroundColor Green
            west build -t menuconfig
        }
        "rebuild" {
            Write-Host "Clean and rebuild..." -ForegroundColor Green
            west build -t pristine
            west build -b $BOARD $APP_DIR
        }
        "attach" {
            Write-Host "Attaching to serial console..." -ForegroundColor Green
            west attach
        }
        default {
            Write-Host "Unknown action: $Action" -ForegroundColor Red
            Write-Host "Available actions: build, flash, clean, pristine, rebuild, menuconfig, attach"
        }
    }
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "`n✓ Success!" -ForegroundColor Green
    } else {
        Write-Host "`n✗ Build failed with exit code: $LASTEXITCODE" -ForegroundColor Red
    }
}
finally {
    Pop-Location
}
