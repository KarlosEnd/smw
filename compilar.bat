@echo off
cd /d "c:\smw\smw pc port\smw"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
MSBuild.exe smw.sln /p:Configuration=Release /p:Platform=x64 /v:q /nologo > build_output.log 2>&1
if %ERRORLEVEL% neq 0 (
    echo.
    echo ==========================================
    echo  ERROR DE COMPILACION
    echo ==========================================
    findstr /i "error" build_output.log
    echo.
    echo Log completo en: build_output.log
    pause
    exit /b 1
)
echo Compilado OK.