# myopencv

1.CMake 配置
cd /d E:\opencv\build_mingw
cmake -G "MinGW Makefiles" ^
  -DCMAKE_INSTALL_PREFIX=E:\opencv\build_mingw\install ^
  -DCMAKE_C_COMPILER=E:\Qt\Qt5.12.8\Tools\mingw730_64\bin\gcc.exe ^
  -DCMAKE_CXX_COMPILER=E:\Qt\Qt5.12.8\Tools\mingw730_64\bin\g++.exe ^
  -DCMAKE_MAKE_PROGRAM=E:\Qt\Qt5.12.8\Tools\mingw730_64\bin\mingw32-make.exe ^
  -DBUILD_SHARED_LIBS=ON ^
  -DCMAKE_BUILD_TYPE=Release ^
  -DWITH_QT=OFF ^
  -DWITH_OPENGL=OFF ^
  -DBUILD_EXAMPLES=OFF ^
  -DBUILD_TESTS=OFF ^
  -DBUILD_opencv_python2=OFF ^
  -DBUILD_opencv_python3=OFF ^
  -DWITH_IPP=OFF ^
  -DBUILD_JAVA=OFF ^
  -DBUILD_PROTOBUF=OFF ^
  -DWITH_PROTOBUF=OFF ^
  -DBUILD_opencv_dnn=OFF ^
  ..

2.编译
cd /d E:\opencv\build_mingw
E:\Qt\Qt5.12.8\Tools\mingw730_64\bin\mingw32-make.exe -j4

3.安装
cd /d E:\opencv\build_mingw
E:\Qt\Qt5.12.8\Tools\mingw730_64\bin\mingw32-make.exe install
