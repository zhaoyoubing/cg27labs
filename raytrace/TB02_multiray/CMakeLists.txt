cmake_minimum_required(VERSION 3.15)

# Define the project/target name in one place here
set(PROJ_NAME TB02_multiray)

project(${PROJ_NAME} LANGUAGES CXX)

# 1. Define the executable target and its source files
add_executable(${PROJ_NAME})

# 2. source
target_sources(${PROJ_NAME}
    PRIVATE
        main.cpp
    )

# the include directory
target_include_directories(${PROJ_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../common
)