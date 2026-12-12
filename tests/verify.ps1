$ErrorActionPreference = 'Stop'
$arm = "$env:LOCALAPPDATA/stm32cube/bundles/gnu-tools-for-stm32/15.3.1+st.1/bin/arm-none-eabi"
foreach ($preset in 'Debug','Release','Debug-RTOS','Release-RTOS') {
    & "$PSScriptRoot/../tools/build.ps1" $preset -Clean
    $base = "$PSScriptRoot/../firmware/stm32h743/build/$preset/stm32h743"
    foreach ($ext in 'elf','hex','bin','map') {
        if (!(Get-Item "$base.$ext").Length) { throw "Empty $ext" }
    }
    $attributes = & "$arm-readelf.exe" -A "$base.elf"
    if (!($attributes -match 'Tag_ABI_VFP_args: VFP registers')) { throw 'Float ABI' }
    $symbols = @{}
    & "$arm-nm.exe" "$base.elf" | ForEach-Object {
        if ($_ -match '^([0-9a-f]+) . (.+)$') {
            $symbols[$Matches[2]] = [Convert]::ToUInt32($Matches[1],16)
        }
    }
    $image = [IO.File]::ReadAllBytes("$base.bin")
    $vectors = @{1='Reset_Handler'; 3='HardFault_Handler'; 70='TIM6_DAC_IRQHandler'}
    if ($preset -like '*-RTOS') {
        $vectors += @{11='SVC_Handler'; 14='PendSV_Handler'; 15='SysTick_Handler'}
    } elseif ($symbols.ContainsKey('vTaskStartScheduler')) { throw 'Unexpected RTOS' }
    foreach ($slot in $vectors.Keys) {
        $handler = $symbols[$vectors[$slot]]
        if (!$handler -or $handler -eq $symbols.Default_Handler -or
            [BitConverter]::ToUInt32($image,4*$slot) -ne ($handler -bor 1)) {
            throw "Bad vector $slot"
        }
    }
    if ($symbols.g_pfnVectors -ne 0x08000000 -or $image.Length -gt 2MB -or
        [BitConverter]::ToUInt32($image,0) -ne 0x20020000 -or
        $symbols._sstack -ne 0x2001e000 -or $symbols._Min_Heap_Size -ne 1024 -or
        !$symbols._ebss -or $symbols._ebss + 1024 -gt $symbols._sstack) { throw 'Memory layout' }

    $reset = (& "$arm-objdump.exe" -d --disassemble=Reset_Handler "$base.elf") -join ' '
    if ($reset -notmatch '<SystemInit>.*<__libc_init_array>.*<main>') { throw 'Startup order' }
    $ctor = $symbols['_GLOBAL__sub_I_app_run']
    $found = $false
    for ($i=$symbols.__init_array_start; $i -lt $symbols.__init_array_end; $i+=4) {
        if ([BitConverter]::ToUInt32($image,$i-0x08000000) -eq ($ctor -bor 1)) { $found = $true }
    }
    if (!$ctor -or !$found) { throw 'C++ constructor' }
    Write-Output "PASS $preset"
}
