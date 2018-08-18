@echo off
if "%VCINSTALLDIR%"=="" (
	echo "Error. Run vcvars64.bat"
	GOTO:eof
)

rmdir /s /q Debug
mkdir Debug
cd Debug
cmake -G Ninja ../..
