# ============================================================
#  深渊军团 · 构建
#
#  工程结构（只读部分已给好）：
#      CMakeLists.txt             ← 你要写
#      include/unit.h             只读
#      include/report.h           只读
#      include/battle.h           只读
#      src/main.cpp               只读
#      include/robot.h            ← 你要写
#      src/robot.cpp              ← 你要写
#      include/enemy.h            ← 你要写
#      src/enemy.cpp              ← 你要写
#      include/army_manager.h     ← 你要写
#      src/army_manager.cpp       ← 你要写
#      src/battle.cpp             ← 你要写
#      src/stages.cpp             ← 你要写
#
#  要求：
#    · C++17
#    · 除 main.cpp 外的所有 .cpp 编成静态库 legion_core
#    · 可执行文件名 legion
#    · 头文件目录 include/
# ============================================================

cmake_minimum_required(VERSION 3.20)
project(AbyssLegion LANGUAGES CXX)

# >>> 在这里写 CMake 配置 <<<

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(
    legion_core STATIC
    src/robot.cpp
    src/enemy.cpp
    src/army_manager.cpp
    src/battle.cpp
    src/stages.cpp
)# 创建静态库，把main以外的cpp都编进去

target_include_directories(legion_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
# 告诉编译器头文件去哪里找

add_executable(legion src/main.cpp) 
# main.cpp作为程序入口，可执行程序叫legion

target_link_libraries(legion PRIVATE legion_core)
# 把legion.exe链接到legion_core静态库

set_target_properties(legion PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
# 将 legion.exe 放在 build 目录下

# cmake -S . -B build-ninja -G Ninja
# cmake --build build-ninja -j 8

# git init

# @"
# build/
# build-ninja/
# *.exe
# *.a
# "@ | Set-Content .gitignore

# git add CMakeLists.txt .gitignore include/ src/
# git commit -m "001-完善CMakeLists.txt" 
# git branch -M main
# git remote add origin https://github.com/Mavicer/ckyf-C-Visual-Assessment.git
# git push -u origin main