cmake_minimum_required(VERSION 3.10)
project(sem17)

# Установка стандарта C++
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Создание одного исполняемого файла из всех исходников
add_executable(run
    main.cpp

)

# Опции компиляции для предупреждений
target_compile_options(run PRIVATE
    -Wall
    -Wextra
    -pedantic
)
