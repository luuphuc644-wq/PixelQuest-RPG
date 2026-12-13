$ErrorActionPreference='Stop'
$bin=Split-Path (Get-Command g++.exe).Source
$seen=@{}
function Copy-GameDependency($file){
  foreach($line in (& "$bin/objdump.exe" -p $file | Select-String 'DLL Name:')){
    $name=($line.Line -split 'DLL Name: ')[1].Trim()
    $src=Join-Path $bin $name
    if(!$seen[$name] -and (Test-Path -LiteralPath $src)){
      $seen[$name]=$true
      Copy-Item -LiteralPath $src -Destination "$PSScriptRoot/build"
      Copy-GameDependency $src
    }
  }
}
Copy-GameDependency "$PSScriptRoot/build/PixelQuest.exe"
$seen.Keys
