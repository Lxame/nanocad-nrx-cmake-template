mkdir build
cd build
cmake -A x64 -T v142 ..
cmake --build . --config Release
cd ..