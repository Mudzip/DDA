cmake_minimum_required(VERSION 3.10)
project(TugasGrafikaDDA)

set(CMAKE_CXX_STANDARD 17)

# 1. Definisikan di mana letak folder FreeGLUT
# (Ini mengarah ke folder 'freeglut' yang Anda copy ke dalam project)
set(GLUT_ROOT_PATH ${CMAKE_SOURCE_DIR}/freeglut)

# 2. Beritahu CMake di mana header (.h) dan library (.lib) berada
include_directories(${GLUT_ROOT_PATH}/include)
# Arahkan ke folder x64 yang ada di dalam folder lib
link_directories(${GLUT_ROOT_PATH}/lib/x64)

# 3. Cari paket OpenGL standar (bawaan Windows)
find_package(OpenGL REQUIRED)

# 4. Definisikan file executable
add_executable(TugasGrafikaDDA main.cpp)

# 5. Link (sambungkan) library OpenGL dan FreeGLUT ke program Anda
# Perhatikan urutannya: freeglut dulu, baru opengl32
target_link_libraries(TugasGrafikaDDA
        freeglut
        OpenGL::GL
        OpenGL::GLU
)