# Builds the command line tool (tidyup.exe) and the window (tidyup-desktop.exe).
# With -Test, runs every test instead. With -Shortcut, also puts a shortcut to the window on your desktop.
param([switch]$Test, [switch]$Shortcut)
$ErrorActionPreference = 'Stop'

# Blood trusts Microsoft's headers only where these variables say they are.
if (-not $env:VCToolsInstallDir) {
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (-not (Test-Path $vswhere)) { throw 'Visual Studio Build Tools were not found.' }
    $vs = & $vswhere -products * -latest -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if (-not $vs) { throw 'The Visual Studio C++ tools were not found.' }
    $version = (Get-Content "$vs\VC\Auxiliary\Build\Microsoft.VCToolsVersion.default.txt" -TotalCount 1).Trim()
    $env:VCToolsInstallDir = "$vs\VC\Tools\MSVC\$version\"
}
if (-not $env:WindowsSdkDir) {
    $env:WindowsSdkDir = (Get-ItemProperty 'HKLM:\SOFTWARE\WOW6432Node\Microsoft\Microsoft SDKs\Windows\v10.0').InstallationFolder
}

Push-Location $PSScriptRoot
try {
    if ($Test) {
        & blood test
        exit $LASTEXITCODE
    }
    foreach ($program in @(@('tidyup.main', 'tidyup.exe'), @('tidyup.desktop.main', 'tidyup-desktop.exe'))) {
        & blood build $program[0] -o $program[1]
        if ($LASTEXITCODE -ne 0) { throw "Could not build $($program[1])." }
    }
    if ($Shortcut) {
        $link = (New-Object -ComObject WScript.Shell).CreateShortcut("$([Environment]::GetFolderPath('Desktop'))\tidyup.lnk")
        $link.TargetPath = "$PSScriptRoot\tidyup-desktop.exe"
        $link.WorkingDirectory = $PSScriptRoot
        $link.Description = 'Sort a folder into subfolders'
        $link.Save()
        "Shortcut: $($link.FullName)"
    }
} finally {
    Pop-Location
}
