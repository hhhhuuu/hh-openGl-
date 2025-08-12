cmake_minimum_required(VERSION 3.28)
project(learn)

set(CMAKE_CXX_STANDARD 17)

# 添加头文件搜索路径
include_directories("./include")

# 添加库文件搜索路径
link_directories("./lib")

# 查找源代码
file(GLOB_RECURSE src_dir
        "./src/*.cpp"
        "./src/*.c"
        "./src/*.h"

)

# 添加可执行文件
add_executable(${PROJECT_NAME} ${src_dir})

# 链接库文件

target_link_libraries(${PROJECT_NAME}
    glfw3
        openGL32
        glu32
        libfreeglut.a
)