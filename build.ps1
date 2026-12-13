$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force .deps | Out-Null
function Get-ProjectFile($url,$dest,$digest){
 if(!(Test-Path $dest)){curl.exe -fsSL $url -o $dest}
 if((Get-FileHash $dest).Hash -ne $digest){throw "Invalid download $dest"}
}
Get-ProjectFile 'https://codeload.github.com/raysan5/raylib/zip/refs/tags/5.5' '.deps/ray.zip' '00E8A7C85F7A5221E56EE8E4E1C6642B773EAE73D29379A91C8AC5149E803F42'
Get-ProjectFile 'https://raw.githubusercontent.com/nlohmann/json/v3.11.3/single_include/nlohmann/json.hpp' '.deps/json.hpp' '9BEA4C8066EF4A1C206B2BE5A36302F8926F7FDC6087AF5D20B417D0CF103EA6'
if(!(Test-Path .deps/raylib-5.5/CMakeLists.txt)){tar -xf .deps/ray.zip -C .deps}
npm.cmd ci --prefix backend --ignore-scripts --no-audit
if($LASTEXITCODE){throw 'npm ci failed'}
cmake -S game-client -B build -G Ninja
if($LASTEXITCODE){throw 'CMake failed'}
cmake --build build -j 4
if($LASTEXITCODE){throw 'Compilation failed'}
./runtime.ps1
