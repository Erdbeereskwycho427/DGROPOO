@echo off
setlocal
cd /d "%~dp0Proyecto\DemoTemplateOGL\DemoTemplateOGL"
if not exist "DemoTemplateOGL.exe" (echo FALTA EL EJECUTABLE. EXTRAIGA TODO EL ZIP. & pause & exit /b 1)
start "" /wait "DemoTemplateOGL.exe"
