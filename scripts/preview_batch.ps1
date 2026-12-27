param(
    [ValidateRange(1, 7)]
    [int]$Batch = 1,
    [string]$OutDir = ".\renders\preview-batch$Batch"
)

$ErrorActionPreference = "Stop"
$Exe = ".\bin\lumen.exe"
if (-not (Test-Path $Exe)) {
    Write-Error "Missing $Exe. Download LumenForge-v1.0.0-win64.zip or build with CMake + Ninja first."
}

$StartId = ($Batch - 1) * 10 + 1
$EndId = $Batch * 10
$Files = Get-ChildItem -Path ".\recipes\catalog" -Recurse -Filter "*.json" |
    Where-Object {
        if ($_.BaseName -match '^(\d{2})-') {
            $n = [int]$Matches[1]
            $n -ge $StartId -and $n -le $EndId
        } else { $false }
    } | Sort-Object Name

New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
Write-Host "Rendering 640x360 peak-frame PNG previews for Batch $Batch (#$StartId-#$EndId)..." -ForegroundColor Cyan

foreach ($f in $Files) {
    $json = Get-Content $f.FullName -Raw | ConvertFrom-Json
    $json.format = "png"
    $json.width = 640
    $json.height = 360
    $json.samples = 2
    $sec = if ($json.seconds) { [double]$json.seconds } else { 5.0 }
    # Render 3 key storytelling beats: Telegraph (25%), Climax (58%), Aftermath (80%)
    foreach ($beat in @(
        @{ Name = "1-telegraph"; Ratio = 0.25 },
        @{ Name = "2-climax";    Ratio = 0.58 },
        @{ Name = "3-aftermath"; Ratio = 0.80 }
    )) {
        $json | Add-Member -NotePropertyName "time" -NotePropertyValue ([Math]::Round($sec * $beat.Ratio, 2)) -Force
        $payload = $json | ConvertTo-Json -Depth 12 -Compress
        $res = $payload | & $Exe render - --out $OutDir | ConvertFrom-Json
        $dest = Join-Path $OutDir "$($f.BaseName)_$($beat.Name).png"
        Copy-Item -Force $res.output $dest
    }
    Write-Host "  [OK] $($f.BaseName) -> 3 beat frames" -ForegroundColor Green
}

Write-Host "Done! Preview PNGs saved to $OutDir" -ForegroundColor Yellow
