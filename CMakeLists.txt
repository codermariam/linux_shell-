cmake_minimum_required(VERSION 3.10)
project(LinuxShell)

set(CMAKE_CXX_STANDARD 17)

# Add source files
set(SOURCES
    src/main.cpp
    src/Shell.cpp
)

# Create executable
add_executable(linux_shell ${SOURCES})
