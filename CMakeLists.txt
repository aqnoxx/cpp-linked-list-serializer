cmake_minimum_required(VERSION 3.16)

project(ListTask LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ListTask main.cpp
    list_serializer.h list_serializer.cpp
)

include(GNUInstallDirs)
install(TARGETS ListTask
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
