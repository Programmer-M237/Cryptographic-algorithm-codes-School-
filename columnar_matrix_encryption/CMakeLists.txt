cmake_minimum_required(VERSION 3.16)

project(columnar_matrix_encryption LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(columnar_matrix_encryption main.cpp)

include(GNUInstallDirs)
install(TARGETS columnar_matrix_encryption
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
