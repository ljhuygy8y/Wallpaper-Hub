$ErrorActionPreference = 'Stop'

$root = Split-Path -Parent $PSScriptRoot
$buildDir = Join-Path $root 'build'
$output = Join-Path $buildDir 'wallpaper_manager.exe'
$includeDir = Join-Path $root 'include'
$sourceDir = Join-Path $root 'src'

$compiler = Get-Command g++ -ErrorAction SilentlyContinue
$compilerPath = if ($null -eq $compiler) { '' } else { $compiler.Source }

if ($compilerPath -eq '' -and (Test-Path 'C:\msys64\ucrt64\bin\g++.exe')) {
    $compilerPath = 'C:\msys64\ucrt64\bin\g++.exe'
    $env:PATH = 'C:\msys64\ucrt64\bin;C:\msys64\usr\bin;' + $env:PATH
}

if ($compilerPath -eq '') {
    throw 'g++ was not found. Install MSYS2 UCRT64 or add g++ to PATH.'
}

New-Item -ItemType Directory -Force -Path $buildDir | Out-Null

$sources = Get-ChildItem -Path $sourceDir -Recurse -Filter *.cpp |
    Sort-Object FullName |
    ForEach-Object { $_.FullName }

$args = @(
    '-std=c++17',
    '-Wall',
    '-Wextra',
    '-Wpedantic',
    '-I', $includeDir
) + $sources + @('-o', $output, '-luser32')

& $compilerPath @args
exit $LASTEXITCODE
