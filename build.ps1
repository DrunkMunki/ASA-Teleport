$ErrorActionPreference = 'Stop'

function Run([string]$tool) {
    & $tool @args
    if ($LASTEXITCODE -ne 0) { throw "$tool failed with exit code $LASTEXITCODE" }
}

Push-Location $PSScriptRoot
try {
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    $vs = & $vswhere -latest -products '*' -version '[17.0,18.0)' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if (!$vs) { throw 'Install Visual Studio 2022 Build Tools with Desktop development with C++.' }
    $bin = "$vs\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin"
    if (!(Test-Path "$bin\cmake.exe")) { throw 'Install C++ CMake tools for Windows in Visual Studio Installer.' }

    if (!(Test-Path '.deps/AsaApi')) {
        Run gh repo clone ArkServerApi/AsaApi .deps/AsaApi '--' --depth 1 --branch 2.11
    }
    if ((git -C .deps/AsaApi rev-parse HEAD) -ne 'bd376a0422291b0b1bf15a0b7868e7e275605da9') {
        throw 'Expected AsaApi 2.11 headers in .deps/AsaApi.'
    }
    $archive = '.deps/AsaApi_2.11.zip'
    if (!(Test-Path $archive)) {
        Run gh release download 2.11 -R ArkServerApi/AsaApi --pattern AsaApi_2.11.zip --dir .deps
    }
    if ((Get-FileHash $archive -Algorithm SHA256).Hash -ne '64f5f1165ef73f3439bba3794e77e379489167cc385c0ac5c4717ca60ad3e88a') {
        throw 'AsaApi release checksum mismatch.'
    }
    Run tar -xf $archive -C .deps Lib/AsaApi.lib

    Run "$bin\cmake.exe" -S . -B build -G 'Visual Studio 17 2022' -A x64
    Run "$bin\cmake.exe" --build build --config Release --parallel
    Run "$bin\ctest.exe" --test-dir build -C Release --output-on-failure
    Run "$bin\cmake.exe" --install build --config Release --prefix dist
    Compress-Archive -Path dist/AsaTeleport -DestinationPath dist/AsaTeleport.zip -Force
}
finally {
    Pop-Location
}
