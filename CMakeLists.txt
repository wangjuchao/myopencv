 # CMake 构建配置
 cmake_minimum_required(VERSION 3.16)
project(QtOpenCVDemo VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# ========== Qt 配置 ==========
# Qt 路径（根据你的实际路径修改）
set(CMAKE_PREFIX_PATH "E:/Qt/Qt5.12.8/5.12.8/mingw73_64")

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

# ========== OpenCV 配置 ==========
# 指定 OpenCV 路径
set(OpenCV_DIR "E:/opencv/build_mingw/install/x64/mingw/lib")
find_package(OpenCV REQUIRED)

# ========== 源文件==========
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/videocapturethread.cpp
    src/imageprocessorthread.cpp
)

set(HEADERS
    src/mainwindow.h
    src/videocapturethread.h
    src/imageprocessorthread.h
)

set(UI_FILES
    src/mainwindow.ui
)

# ========== 生成可执行文件 ==========
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${UI_FILES})

# ========== 链接库 ==========
target_link_libraries(${PROJECT_NAME} 
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    ${OpenCV_LIBS}
)

# 包含目录
target_include_directories(${PROJECT_NAME} PRIVATE 
    ${OpenCV_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
