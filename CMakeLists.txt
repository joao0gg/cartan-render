cmake_minimum_required(VERSION 3.21)
project(cartan-render VERSION 0.1.0 LANGUAGES C CXX)

add_subdirectory(extern/glad)

add_library(cartan-render STATIC
  src/renderer.cpp
)
add_library(cartan::render ALIAS cartan-render)

target_include_directories(cartan-render PUBLIC include PRIVATE src)
target_compile_features(cartan-render PUBLIC cxx_std_20)
target_compile_options(cartan-render PRIVATE -Wall -Wextra)
target_link_libraries(cartan-render PRIVATE glad)

if(PROJECT_IS_TOP_LEVEL)
  add_subdirectory(examples/viewer)
endif()
