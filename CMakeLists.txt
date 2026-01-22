cmake_minimum_required(VERSION 3.20)
project(projectalsds1 C)

set(CMAKE_C_STANDARD 11)

# This is the line that was missing or broken
add_executable(projectalsds1
        main.c
        "Encryption and decryption library.c"
        "Security audit and analysis library.c"
)