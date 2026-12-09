cmake_minimum_required(VERSION 3.16)

project(strategy_game
    VERSION 1.0
    DESCRIPTION "Turn-based strategy game (OOP labs 1-3)"
    LANGUAGES CXX
)

# Стандарт C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Все .cpp в текущей папке (автоматически подхватит новые файлы)
file(GLOB SOURCES CONFIGURE_DEPENDS "*.cpp")

# Исполняемый файл
add_executable(strategy_game ${SOURCES})

# Флаги компиляции (без sanitizer)
target_compile_options(strategy_game PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -g
)

# Явно кладём бинарник в build/ (Linux/WSL) или build/ (Windows: build/Debug/ для VS)
set_target_properties(strategy_game PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

# Debug по умолчанию
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()