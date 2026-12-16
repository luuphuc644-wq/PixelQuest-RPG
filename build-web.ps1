$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$python=(Get-Command python.exe -ErrorAction SilentlyContinue | Select-Object -First 1).Source
if(!$python -or $python -like '*WindowsApps*'){$python=(Get-ChildItem "$env:USERPROFILE/AppData/Local/Python/pythoncore-*/python.exe" | Select-Object -First 1).FullName}
$sdk=(Resolve-Path .deps/install).Path
$env:EM_CONFIG="$sdk/pixelquest.config"
$node=(Get-Command node.exe | Select-Object -First 1).Source
@"
import os
BINARYEN_ROOT=os.path.dirname(__file__)
LLVM_ROOT=os.path.join(BINARYEN_ROOT,'bin')
NODE_JS=r'$node'
"@ | Set-Content $env:EM_CONFIG -Encoding ascii
$env:EMSDK_PYTHON=$python
$env:PYTHONUTF8=1
$env:PATH=(Split-Path $python)+';'+$env:PATH
$raw=Get-Content game-client/world.json -Raw -Encoding UTF8
[IO.File]::WriteAllText((Join-Path $PSScriptRoot '.deps/world.inc'),('R"PQ('+$raw+')PQ"'),[Text.UTF8Encoding]::new($false))
$env:EMCC_CORES=4
New-Item -ItemType Directory -Force build/web,build/web-obj | Out-Null
$flags=@('-DPLATFORM_WEB','-DGRAPHICS_API_OPENGL_ES2','-I.deps/raylib-5.5/src','-O2')
$objects=@()
foreach($module in 'rcore','rshapes','rtextures','rtext','rmodels','utils','raudio'){
 $obj="build/web-obj/$module.o"
 if(!(Test-Path $obj)){
  & $python "$sdk/emscripten/emcc.py" @flags -c ".deps/raylib-5.5/src/$module.c" -o $obj
  if($LASTEXITCODE){throw "Web build failed $module"}
 }
 $objects+=$obj
}
& $python "$sdk/emscripten/em++.py" @flags -std=c++17 -I.deps game-client/main.cpp @objects '-sUSE_GLFW=3' '-sALLOW_MEMORY_GROWTH=1' '-sINITIAL_MEMORY=67108864' '-sSTACK_SIZE=2097152' '-sASSERTIONS=1' '-sEXPORTED_RUNTIME_METHODS=HEAPF32' '-sGL_ENABLE_GET_PROC_ADDRESS=1' --embed-file 'game-client/BeVietnamPro-Medium.ttf@BeVietnamPro-Medium.ttf' --embed-file 'game-client/sunset.png@sunset.png' --embed-file 'admin-dashboard/vi.json@vi.json' -o build/web-obj/pixel.js
if($LASTEXITCODE){throw 'Web linking failed'}
# The compiler writes intermediate WebAssembly files. Publish only the
# completed JS/WASM pair so a running local server never sees those files.
Copy-Item -LiteralPath 'build/web-obj/pixel.wasm','build/web-obj/pixel.js' -Destination build/web -Force
Copy-Item game-client/web/* build/web -Force
