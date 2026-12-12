param(
    [ValidateSet('Debug','Release','Debug-RTOS','Release-RTOS')]
    [string]$Preset = 'Debug',
    [switch]$Clean
)
$ErrorActionPreference = 'Stop'
$cmake = "$env:LOCALAPPDATA/stm32cube/bundles/cmake/4.4.3+st.1/bin/cmake.exe"
Push-Location "$PSScriptRoot/../firmware/stm32h743"
try {
    & $cmake --preset $Preset
    if ($LASTEXITCODE) { throw "Configure failed for $Preset" }
    $options = @()
    if ($Clean) { $options += '--clean-first' }
    & $cmake --build --preset $Preset @options
    if ($LASTEXITCODE) { throw "Build failed for $Preset" }
} finally {
    Pop-Location
}
