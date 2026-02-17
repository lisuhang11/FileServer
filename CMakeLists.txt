cmake_minimum_required(VERSION 3.16)
project(ChatIMFileServer VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Boost dependencies
find_package(Boost 1.70 REQUIRED COMPONENTS system filesystem)

# OpenSSL for MD5 and security
find_package(OpenSSL REQUIRED)

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${Boost_INCLUDE_DIRS}
    ${OPENSSL_INCLUDE_DIR}
)

# Source directories
add_subdirectory(src)

# Test executable
add_executable(test_server test/server_test.cpp)
target_link_libraries(test_server
    file_server_core
    ${Boost_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    pthread
)
