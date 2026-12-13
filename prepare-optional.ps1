param([switch]$MySQL,[switch]$Web)
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force .deps | Out-Null
function Expand-ProjectPackage($link,$archive,$sha){
 if(!(Test-Path $archive)){curl.exe -fsSL $link -o $archive}
 if((Get-FileHash $archive).Hash -ne $sha){throw "Unexpected SHA256 $archive"}
 tar -xf $archive -C .deps
 if($LASTEXITCODE){throw 'Extraction failed'}
}
if($MySQL -and !(Test-Path .deps/mysql-8.4.5-winx64/bin/mysqld.exe)){
 Expand-ProjectPackage 'https://downloads.mysql.com/archives/get/p/23/file/mysql-8.4.5-winx64.zip' .deps/mysql.zip '7281F4E98810AF7526EFC6BD38A06FB9AC3692264BC51718ED85A465DBDE7541'
}
if($Web -and !(Test-Path .deps/install/emscripten/emcc.py)){
 Expand-ProjectPackage 'https://storage.googleapis.com/webassembly/emscripten-releases-builds/win/c387d7a7e9537d0041d2c3ae71b7538cc978104e/wasm-binaries.zip' .deps/wasm.zip '388E9FAB2BC9F94E85B1541E6AE0F1D9A5B9DFA9D756D89A0A3FC7ACC052FBD5'
}
