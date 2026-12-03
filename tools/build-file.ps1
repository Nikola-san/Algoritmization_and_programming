param([Parameter(Mandatory = $true)][string]$Source)
$ErrorActionPreference = 'Stop'
$file = Get-Item -LiteralPath $Source
$root = Split-Path $PSScriptRoot -Parent
if ($file.Extension -notin '.c', '.cpp' -and $file.Name -ne 'Practice_1') { throw 'Select a C or C++ source file.' }
if (-not $file.FullName.StartsWith($root + '\', [StringComparison]::OrdinalIgnoreCase)) { throw 'Source must be inside the project.' }
$out = Join-Path (Join-Path $root 'build/active') $file.FullName.Substring($root.Length + 1)
New-Item -ItemType Directory -Force -Path (Split-Path $out -Parent) | Out-Null
$compiler = if ($file.Extension -eq '.cpp') { 'g++.exe' } else { 'gcc.exe' }
$language = if ($file.Extension -eq '.cpp') { 'c++' } else { 'c' }
& "C:/msys64/ucrt64/bin/$compiler" '-x' $language '-g' '-O0' '-D_DEBUG' '-Wall' '-Wextra' $file.FullName '-o' "$out.exe" '-lm'
exit $LASTEXITCODE
