cmake_minimum_required(VERSION 3.16)

project(Vingenere_Encryption LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Vingenere_Encryption main.cpp)

include(GNUInstallDirs)
install(TARGETS Vingenere_Encryption
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
