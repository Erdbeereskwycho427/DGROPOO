@echo off
setlocal
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (echo Instala Visual Studio con desarrollo de escritorio con C++. & pause & exit /b 1)
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\Current\Bin\MSBuild.exe`) do set "MSBUILD_PATH=%%i"
if not defined MSBUILD_PATH (echo No se encontro MSBuild. & pause & exit /b 1)
"%MSBUILD_PATH%" "%~dp0Proyecto\DemoTemplateOGL\DemoTemplateOGL.sln" /m /p:Configuration=Release /p:Platform=x64
if errorlevel 1 (echo Compilacion fallida. Consulta LEEME_ENTREGA.txt. & pause & exit /b 1)
echo Compilacion terminada. Abre JUGAR.cmd.
pause
