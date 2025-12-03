cmake_minimum_required(VERSION 3.15)
project(CompilerDesign LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(compiler
  src/main.cpp
  src/Token.cpp
  src/Utils.cpp
  src/Lexer.cpp
  src/Grammar.cpp
  src/SlrTable.cpp
  src/Parser.cpp
)

target_include_directories(compiler PRIVATE include)
<<<<<<< HEAD

if (WIN32)
  target_link_libraries(compiler PRIVATE Comdlg32)
endif()
=======
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
