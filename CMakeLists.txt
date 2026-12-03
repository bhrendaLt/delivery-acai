cmake_minimum_required(VERSION 3.16)
project(delivery_acai LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(delivery_lib
    src/item_cardapio.cpp
    src/acai_montado.cpp
    src/picole.cpp
    src/carrinho.cpp
    src/erros.cpp
)

target_include_directories(delivery_lib PUBLIC include)

target_compile_options(delivery_lib PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wold-style-cast
    -Wcast-align
    -Wconversion
    -Wsign-conversion
    -Wnon-virtual-dtor
    -Wdouble-promotion
    -Wformat=2
    -Werror
)

add_executable(delivery_app src/main.cpp)
target_link_libraries(delivery_app PRIVATE delivery_lib)
