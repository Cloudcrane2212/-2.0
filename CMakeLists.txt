cmake_minimum_required(VERSION 3.16)
project(Parkour)

# 开启Qt自动处理UI、信号槽
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)

# 查找Qt6必备模块
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

# 加载所有代码文件
add_executable(Parkour
    main.cpp
    mainwindow.h
    mainwindow.cpp
    mainwindow.ui
)

# 链接Qt库
target_link_libraries(Parkour Qt6::Core Qt6::Gui Qt6::Widgets)