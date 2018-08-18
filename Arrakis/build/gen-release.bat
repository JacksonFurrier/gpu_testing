rmdir /s /q Release
mkdir Release
cd Release
cmake -G Ninja -D CMAKE_BUILD_TYPE=Release ../..