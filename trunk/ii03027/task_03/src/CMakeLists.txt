add_library(src_lib STATIC
    pid.cpp
    plant.cpp
)

target_include_directories(src_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(pid_app main.cpp)
target_link_libraries(pid_app PRIVATE src_lib)