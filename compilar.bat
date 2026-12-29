@echo off
setlocal EnableDelayedExpansion
cd /d "c:\smw\smw pc port\smw"

set "VCVARS=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
set "EXE_PATH=x64\Release\smw.exe"
set "VC_LOADED=0"

:build_loop
cls
if "%VC_LOADED%"=="0" (
    if exist "%VCVARS%" (
        call "%VCVARS%" >nul 2>&1
        set "VC_LOADED=1"
    ) else (
        echo No se encontro vcvars64.bat
        goto prompt_after_fail
    )
)

echo Compilando smw.sln (Release x64)...
MSBuild.exe smw.sln /p:Configuration=Release /p:Platform=x64 /v:q /nologo > build_output.log 2>&1

if %ERRORLEVEL% neq 0 (
    echo.
    echo ==========================================
    echo  ERROR DE COMPILACION
    echo ==========================================
    findstr /i "error" build_output.log > errors_only.log
    if exist errors_only.log (
        type errors_only.log
        clip < errors_only.log
        echo.
        echo Errores copiados al portapapeles.
    ) else (
        type build_output.log | clip
        echo Log completo copiado al portapapeles.
    )
    echo Log completo en: build_output.log
    goto prompt_after_fail
)

echo.
echo Compilado OK.

:prompt_run
set "RESP="
set /p "RESP=Abrir el programa? (s/n, o 'exit' para salir): "
if /i "%RESP%"=="exit" goto end_script
if /i "%RESP%"=="s" goto run_exe
if /i "%RESP%"=="y" goto run_exe
if /i "%RESP%"=="n" goto prompt_after_fail
goto prompt_run

:run_exe
if exist "%EXE_PATH%" (
    start "" "%EXE_PATH%"
) else (
    echo No se encontro "%EXE_PATH%". Ajusta EXE_PATH en el .bat.
)
goto prompt_after_fail

:prompt_after_fail
echo.
set "RESP="
set /p "RESP=Volver a compilar? (y/n, o 'exit' para salir): "
if /i "%RESP%"=="exit" goto end_script
if /i "%RESP%"=="y" goto build_loop
if /i "%RESP%"=="s" goto build_loop
if /i "%RESP%"=="n" goto prompt_after_fail
goto prompt_after_fail

:end_script
endlocal
exit /b 0