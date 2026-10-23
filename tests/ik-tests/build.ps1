cmake -B build -G "Ninja" -DCMAKE_MAKE_PROGRAM="D:\Apps\Qt\Tools\Ninja\ninja.exe"
cmake --build build
.\build\ik-test.exe --gtest_color=yes