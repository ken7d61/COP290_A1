cmake_minimum_required(VERSION 3.16)

# Project Name
project(MicroVectorEditor VERSION 1.0 LANGUAGES CXX)
set(CMAKE_AUTOMOC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Enforce standard C++17 (Good for modern features)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6 libraries (Required by assignment)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Add the executable
# We will add more source files here later (e.g., canvas.cpp, shape.cpp)
# Automatically find ALL .cpp files in the folder (and subfolders)
file(GLOB SOURCES "*.cpp")

# Build the executable using all found files
add_executable(MicroVectorEditor ${SOURCES})

# Link the Qt libraries to your executable
target_link_libraries(MicroVectorEditor PRIVATE Qt6::Widgets)

# MacOS specific: Ensure it bundles correctly as an App
set_target_properties(MicroVectorEditor PROPERTIES MACOSX_BUNDLE ON)