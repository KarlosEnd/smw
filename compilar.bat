@echo off
setlocal EnableDelayedExpansion

rem Carpeta donde esta este .bat (si el .bat esta en c:\smw\smw pc port\smw, esto es su raiz)
set "ROOT_DIR=%~dp0"
if "%ROOT_DIR:~-1%"=="\" set "ROOT_DIR=%ROOT_DIR:~0,-1%"

cd /d "%ROOT_DIR%"

set "VCVARS=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
set "EXE_PATH=build\bin-x64-Release\smw.exe"
set "MODS_SRC=mods"
set "MODS_DST=build\bin-x64-Release\mods"
set "VC_LOADED=0"

:build_loop
cls
if "%VC_LOADED%"=="0" (
    if exist "%VCVARS%" (
        call "%VCVARS%" >nul 2>&1
        set "VC_LOADED=1"
    ) else (
        echo No se encontro vcvars64.bat
        goto menu
    )
)

echo Compilando smw.sln (Release x64)...
MSBuild.exe smw.sln /p:Configuration=Release /p:Platform=x64 /v:q /nologo > build_output.log 2>&1
set "BUILD_RC=!ERRORLEVEL!"

if !BUILD_RC! neq 0 (
    echo.
    echo ==========================================
    echo  ERROR DE COMPILACION
    echo ==========================================
    if exist errors_only.log del /q errors_only.log
    findstr /i "error" build_output.log > errors_only.log
    for %%F in (errors_only.log) do set "ERR_SIZE=%%~zF"
    if !ERR_SIZE! gtr 0 (
        type errors_only.log
        clip < errors_only.log
        echo.
        echo Errores copiados al portapapeles.
    ) else (
        type build_output.log | clip
        echo Log completo copiado al portapapeles.
    )
    echo Log completo en: build_output.log
) else (
    echo.
    echo Compilado OK.
    if exist "%MODS_SRC%" (
        echo Copiando mods a "%MODS_DST%"...
        robocopy "%MODS_SRC%" "%MODS_DST%" /E /NFL /NDL /NJH /NJS >nul
        set "COPY_RC=!ERRORLEVEL!"
        if !COPY_RC! leq 7 (
            echo Carpeta mods copiada OK.
        ) else (
            echo AVISO: Error al copiar mods ^(codigo !COPY_RC!^).
        )
    ) else (
        echo AVISO: No se encontro la carpeta "%MODS_SRC%".
    )
)

:menu
echo.
set "RESP="
set /p "RESP=[c] compilar, [e] ejecutar, [s] salir: "
if /i "%RESP%"=="c" goto build_loop
if /i "%RESP%"=="e" goto run_exe
if /i "%RESP%"=="s" goto end_script
if /i "%RESP%"=="exit" goto end_script
goto menu

:run_exe
if exist "%EXE_PATH%" (
    start "" "%EXE_PATH%"
) else (
    echo No se encontro "%EXE_PATH%".
)
goto menu

:end_script
endlocal
exit /b 0