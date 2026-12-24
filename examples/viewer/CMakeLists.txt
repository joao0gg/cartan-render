find_package(glfw3 REQUIRED)

add_executable(viewer main.cpp)
target_compile_options(viewer PRIVATE -Wall -Wextra)
target_link_libraries(viewer PRIVATE cartan::render glfw)
