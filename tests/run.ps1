$ErrorActionPreference='Stop'
Push-Location (Split-Path $PSScriptRoot -Parent)
try {
    if(Test-Path build/figma){throw 'Use a clean build directory for fixtures.'}
    New-Item -ItemType Directory -Path build/figma/logs,build/figma/scripts,build/figma/assets | Out-Null
    foreach($pair in @(@('cover.PNG',2496000),@('notes.pdf',1040000),@('scripts/main.js',624000))){
        [IO.File]::WriteAllBytes((Join-Path "$PWD/build/figma" $pair[0]),[byte[]]::new($pair[1]))
    }
    cl.exe /nologo /utf-8 /EHsc /std:c++20 /DUNICODE /D_UNICODE /DNOMINMAX /Itests /Fobuild/test.obj /Febuild/test.exe tests/check.cpp ole32.lib oleaut32.lib uuid.lib shell32.lib shlwapi.lib d2d1.lib dwrite.lib dwmapi.lib gdi32.lib user32.lib oleacc.lib advapi32.lib
    if($LASTEXITCODE){throw 'Compile failed'}
    & .\build\test.exe
    if($LASTEXITCODE){throw 'Tests failed'}
} finally { Pop-Location }
