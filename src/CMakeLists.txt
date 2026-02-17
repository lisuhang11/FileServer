# Core library
add_library(file_server_core STATIC
    network/tcp_server.cpp
    upload/chunked_upload.cpp
    storage/storage_manager.cpp
    storage/local_storage.cpp
    storage/minio_storage.cpp
    utils/md5_hash.cpp
    security/auth.cpp
    security/jwt.cpp
    preview/preview_manager.cpp
    management/file_manager.cpp
    management/recycle_bin.cpp
    platform/storage_platform.cpp
)

target_link_libraries(file_server_core
    ${Boost_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    pthread
)

# Main server executable
add_executable(file_server main.cpp)
target_link_libraries(file_server
    file_server_core
    ${Boost_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    pthread
)
