# PowerShell Script to Prepare SD Card for DFPlayer Mini
# This script copies audio files from assets/audio/ and renames them
# to the numbered format required by DFPlayer Mini (0001.mp3, 0002.mp3, etc.)

param(
    [Parameter(Mandatory=$false)]
    [string]$SDCardDrive = "F:",
    
    [Parameter(Mandatory=$false)]
    [switch]$UseMinified = $false,
    
    [Parameter(Mandatory=$false)]
    [switch]$ConvertToMP3 = $false
)

# Get the project root directory (parent of tools/)
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$AudioSourceDir = Join-Path $ProjectRoot "assets\audio"

# File mapping: SD card number -> source filename
# (some sounds are reused for multiple purposes)
$FileMapping = @(
    @{ Number = 1; Source = "swoosh";      Purpose = "Startup sound" }
    @{ Number = 2; Source = "sparkle";     Purpose = "Sparkle effect" }
    @{ Number = 3; Source = "chimes";      Purpose = "Chimes" }
    @{ Number = 4; Source = "wand";        Purpose = "Wand activation" }
    @{ Number = 5; Source = "swoosh";      Purpose = "Swoosh effect" }
    @{ Number = 6; Source = "box_opening"; Purpose = "Box opening" }
    @{ Number = 7; Source = "box_closing"; Purpose = "Box closing" }
    @{ Number = 8; Source = "sparkle";     Purpose = "Spell effect" }
)

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "DFPlayer Mini SD Card Preparation Tool" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Validate SD card drive exists
if (-not (Test-Path $SDCardDrive)) {
    Write-Host "ERROR: SD card drive '$SDCardDrive' not found!" -ForegroundColor Red
    Write-Host "Please check that:" -ForegroundColor Yellow
    Write-Host "  1. SD card is inserted" -ForegroundColor Yellow
    Write-Host "  2. Drive letter is correct (default: F:)" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "Usage: .\prepare_sd_card.ps1 -SDCardDrive E:" -ForegroundColor Yellow
    Write-Host "       .\prepare_sd_card.ps1 -UseMinified" -ForegroundColor Yellow
    exit 1
}

# Validate source directory exists
if (-not (Test-Path $AudioSourceDir)) {
    Write-Host "ERROR: Audio source directory not found!" -ForegroundColor Red
    Write-Host "Expected location: $AudioSourceDir" -ForegroundColor Yellow
    exit 1
}

Write-Host "Configuration:" -ForegroundColor Green
Write-Host "  SD Card Drive: $SDCardDrive" -ForegroundColor White
Write-Host "  Source Directory: $AudioSourceDir" -ForegroundColor White
Write-Host "  Use Minified Files: $UseMinified" -ForegroundColor White
Write-Host "  Convert to MP3: $ConvertToMP3" -ForegroundColor White
Write-Host ""

# Determine file suffix based on UseMinified flag
$FileSuffix = if ($UseMinified) { "-min.wav" } else { ".wav" }

# Ask for confirmation
Write-Host "This will copy files to: $SDCardDrive" -ForegroundColor Yellow
$confirmation = Read-Host "Continue? (Y/N)"
if ($confirmation -ne 'Y' -and $confirmation -ne 'y') {
    Write-Host "Operation cancelled." -ForegroundColor Yellow
    exit 0
}

Write-Host ""
Write-Host "Processing files..." -ForegroundColor Cyan
Write-Host ""

$SuccessCount = 0
$ErrorCount = 0
$FileMapContent = @()
$FileMapContent += "# DFPlayer Mini SD Card File Mapping"
$FileMapContent += "# Generated: $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')"
$FileMapContent += ""
$FileMapContent += "File Number | SD Card Filename | Original Source File        | Purpose"
$FileMapContent += "----------- | ---------------- | --------------------------- | -------"

foreach ($entry in $FileMapping) {
    $SourceBasename = $entry.Source
    $FileNumber = $entry.Number
    $Purpose = $entry.Purpose
    
    # Construct source filename
    $SourceFile = Join-Path $AudioSourceDir "$SourceBasename$FileSuffix"
    
    # Check if source file exists
    if (-not (Test-Path $SourceFile)) {
        Write-Host "  [SKIP] $SourceBasename - Source file not found: $SourceFile" -ForegroundColor Yellow
        $ErrorCount++
        continue
    }
    
    # Construct destination filename (DFPlayer requires 4-digit format)
    $DestFilename = "{0:D4}.wav" -f $FileNumber
    $DestFile = Join-Path $SDCardDrive $DestFilename
    
    # Copy file
    try {
        Copy-Item -Path $SourceFile -Destination $DestFile -Force
        Write-Host "  [OK] $DestFilename <- $SourceBasename$FileSuffix" -ForegroundColor Green
        
        # Get file size for reporting
        $FileSize = (Get-Item $DestFile).Length
        $FileSizeKB = [math]::Round($FileSize / 1KB, 1)
        Write-Host "       Size: $FileSizeKB KB" -ForegroundColor Gray
        
        # Add to file map
        $FileMapContent += "{0,-11} | {1,-16} | {2,-27} | {3}" -f $FileNumber, $DestFilename, "$SourceBasename$FileSuffix", $Purpose
        
        $SuccessCount++
    }
    catch {
        Write-Host "  [ERROR] Failed to copy $SourceBasename" -ForegroundColor Red
        Write-Host "          $($_.Exception.Message)" -ForegroundColor Red
        $ErrorCount++
    }
}

# Write file mapping reference to SD card
$FileMapPath = Join-Path $SDCardDrive "_FILEMAP.txt"
try {
    $FileMapContent | Out-File -FilePath $FileMapPath -Encoding UTF8
    Write-Host ""
    Write-Host "File mapping reference saved to: _FILEMAP.txt" -ForegroundColor Cyan
}
catch {
    Write-Host ""
    Write-Host "Warning: Could not write file mapping to SD card" -ForegroundColor Yellow
}

# Summary
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Summary:" -ForegroundColor Cyan
Write-Host "  Files copied successfully: $SuccessCount" -ForegroundColor Green
if ($ErrorCount -gt 0) {
    Write-Host "  Errors: $ErrorCount" -ForegroundColor Red
}
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

if ($SuccessCount -gt 0) {
    Write-Host "Next steps:" -ForegroundColor Yellow
    Write-Host "  1. Safely eject the SD card" -ForegroundColor White
    Write-Host "  2. Insert SD card into DFPlayer Mini" -ForegroundColor White
    Write-Host "  3. Upload firmware to ESP32" -ForegroundColor White
    Write-Host "  4. Open Serial Monitor to verify initialization" -ForegroundColor White
    Write-Host ""
    Write-Host "Note: DFPlayer requires FAT32 format. If files don't play," -ForegroundColor Yellow
    Write-Host "      reformat the SD card as FAT32 and run this script again." -ForegroundColor Yellow
}

if ($ErrorCount -gt 0) {
    exit 1
}

exit 0
