cmake_minimum_required(VERSION 3.16)
project(StackAllocator LANGUAGES CXX)

add_library(stack_allocator INTERFACE)
add_library(stack_allocator::stack_allocator ALIAS stack_allocator)

target_include_directories(stack_allocator
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(stack_allocator INTERFACE cxx_std_20)
