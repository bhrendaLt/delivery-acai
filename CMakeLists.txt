cmake_minimum_required(VERSION 3.16)
project(delivery_acai LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_GUI "Compila a interface grafica Qt 6" ON)

set(DELIVERY_WARNING_FLAGS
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

add_library(delivery_lib
    src/item_cardapio.cpp
    src/acai_montado.cpp
    src/picole.cpp
    src/carrinho.cpp
    src/erros.cpp
)

target_include_directories(delivery_lib PUBLIC include)
target_compile_options(delivery_lib PRIVATE ${DELIVERY_WARNING_FLAGS})

add_executable(delivery_app src/main.cpp)
target_link_libraries(delivery_app PRIVATE delivery_lib)
target_compile_options(delivery_app PRIVATE ${DELIVERY_WARNING_FLAGS})

if(BUILD_GUI)
    set(CMAKE_AUTOMOC ON)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    add_executable(delivery_gui
        include/gui/janela_acai.hpp
        src/gui/janela_acai.cpp
        src/gui/main_gui.cpp
    )

    target_include_directories(delivery_gui PRIVATE include)
    target_link_libraries(delivery_gui PRIVATE delivery_lib Qt6::Widgets)
    target_compile_options(delivery_gui PRIVATE ${DELIVERY_WARNING_FLAGS})
endif()
