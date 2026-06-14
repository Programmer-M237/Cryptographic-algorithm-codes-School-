cmake_minimum_required(VERSION 3.16)

project(Caesar_encryption LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Caesar_encryption main.cpp)

include(GNUInstallDirs)
install(TARGETS Caesar_encryption
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
