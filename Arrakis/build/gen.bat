@echo off
if "%VCINSTALLDIR%"=="" (
	echo "Error. Run vcvars64.bat"
	GOTO:eof
)

rmdir /s /q Debug
mkdir Debug
cd Debug
cmake -G Ninja -D CMAKE_BUILD_TYPE=Debug --graphviz=dependency-graph/target-dependency-graph.dot ../..
cd ..

rmdir /s /q Release
mkdir Release
cd Release
cmake -G Ninja -D CMAKE_BUILD_TYPE=Release ../..
cd ..

rmdir /s /q RelWithDebInfo
mkdir RelWithDebInfo
cd RelWithDebInfo
cmake -G Ninja -D CMAKE_BUILD_TYPE=RelWithDebInfo ../..
cd ..