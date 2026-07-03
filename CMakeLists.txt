cmake_minimum_required(VERSION 3.24)
project(Mastermind VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Mastermind
    main.cpp
    ColorSquare.cpp
    Utility.cpp
    Mastermind.cpp
    resources.qrc
)

target_link_libraries(Mastermind PRIVATE Qt6::Widgets)

option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

if(ENABLE_ASAN)
    target_compile_options(Mastermind PRIVATE
        -fsanitize=address
        -fno-omit-frame-pointer
        -g
    )

    target_link_options(Mastermind PRIVATE
        -fsanitize=address
    )
endif()