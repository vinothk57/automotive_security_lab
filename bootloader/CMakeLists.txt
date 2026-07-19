cmake_minimum_required(VERSION 3.16)

project(SecureBoot C)

set(CMAKE_C_STANDARD 17)

find_package(OpenSSL REQUIRED)

include_directories(include)

add_executable(bootloader
    src/main.c
    src/bootloader.c
)

target_link_libraries(bootloader OpenSSL::Crypto)
