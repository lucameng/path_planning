cmake_minimum_required(VERSION 3.10)
project(PathPlanning)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 添加 include 目录
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/src/astar)

# 设置源文件
# set(SRC_FILES
#     src/astar/AStarFinder.cpp
#     src/astar/IDAStarFinder.cpp
#     src/jps/JPFAlwaysMoveDiagonally.cpp
#     src/jps/JPFMoveDiagonallyIfAtMostOneObstacle.cpp
#     src/jps/JPFMoveDiagonallyIfNoObstacles.cpp
#     src/jps/JPFNeverMoveDiagonally.cpp
#     src/jps/JumpPointFinderBase.cpp
# )

FILE(GLOB_RECURSE SRC_FILES
    src/astar/*.cpp
	src/jps/*.cpp
    src/dijkstra/*.cpp
)


# 创建可执行文件
add_executable(test_main test/test_astar.cpp ${SRC_FILES})
add_executable(test_jps test/test_jps.cpp ${SRC_FILES})
add_executable(test_dijkstra test/test_dijkstra.cpp ${SRC_FILES})

# 如果需要链接其他库，可以在此添加
target_include_directories(test_main PRIVATE ${CMAKE_SOURCE_DIR}/src/astar)
target_include_directories(test_jps PRIVATE ${CMAKE_SOURCE_DIR}/src/jps)
target_include_directories(test_dijkstra PRIVATE ${CMAKE_SOURCE_DIR}/src/astar)
target_include_directories(test_dijkstra PRIVATE ${CMAKE_SOURCE_DIR}/src/dijkstra)