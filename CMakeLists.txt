cmake_minimum_required(VERSION 3.20)

project(Container C)

# ============================================================
# 1. list 模块
# ============================================================
add_library(list STATIC
    list/list.c
)

target_include_directories(list
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/list
)

# ============================================================
# 2. priority_list 模块 (依赖 list)
# ============================================================
add_library(priority_list STATIC
    priority_list/priority_list.c
)

target_include_directories(priority_list
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/priority_list
    ${CMAKE_CURRENT_SOURCE_DIR}/list    # 编译时能找到 list.h
)

# 链接 list 库 (同时会继承 list 的 PUBLIC 头文件路径)
target_link_libraries(priority_list
    PUBLIC
    list    # PUBLIC 表示链接 priority_list 的模块也会自动链接 list
)
 
# ============================================================
# 3. queue 模块 (如果有依赖，类似添加)
# ============================================================
add_library(queue STATIC
    queue/queue.c
)

target_include_directories(queue
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/queue
)

# ============================================================
# 4. Container 聚合库 (可选，方便上层统一链接)
# ============================================================
 add_library(Container INTERFACE
     main.c)

 target_link_libraries(Container
     INTERFACE
     list
     priority_list
     queue
 )

#add_executable(Container main.c)
#
#target_link_libraries(Container
#    PRIVATE
#    list
#    priority_list
#    queue
#)
