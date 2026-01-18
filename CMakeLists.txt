# CMakeLists.txt
# amber: Amber's Demonstration Client
# # Copyright (C) 2026 Jeffrey M. Engelmann

cmake_minimum_required(VERSION 3.31)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Experimental option to install vcpkg dependencies along with the target
set(X_VCPKG_APPLOCAL_DEPS_INSTALL ON CACHE BOOL "")

project(amber LANGUAGES C CXX VERSION 0.1.0.0)

include(GNUInstallDirs)

# Require Windows
if(NOT WIN32)
    message(FATAL_ERROR "Only Windows builds are supported")
endif()

# Find dependencies
find_package(WIL CONFIG REQUIRED)
find_package(maggie CONFIG REQUIRED)
find_package(treasure CONFIG REQUIRED)

# Build the executable
add_executable(amber "src/amber.cpp" "src/amber.rc")

if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(amber PRIVATE /W4 /WX)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(amber PRIVATE -Wall -Wextra -Werror
        -Wno-c++98-compat)
endif()

target_compile_definitions(amber PRIVATE AMBER_VERSION=\"${PROJECT_VERSION}\")
target_compile_definitions(amber PRIVATE AMBER_VERSION_MAJOR=${PROJECT_VERSION_MAJOR})
target_compile_definitions(amber PRIVATE AMBER_VERSION_MINOR=${PROJECT_VERSION_MINOR})
target_compile_definitions(amber PRIVATE AMBER_VERSION_PATCH=${PROJECT_VERSION_PATCH})
target_compile_definitions(amber PRIVATE AMBER_VERSION_TWEAK=${PROJECT_VERSION_TWEAK})

target_link_libraries(amber PRIVATE
    WIL::WIL
    maggie::maggie
    treasure::treasure)

# Install the executable
install(TARGETS amber RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

###############################################################################
