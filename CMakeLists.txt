cmake_minimum_required(VERSION 3.20)
project(opengl_maze VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find required packages
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)

# Source files
set(SOURCES
    src/main.cpp
    src/Shader.cpp
    src/Camera.cpp
    src/Texture.cpp
    src/Mesh.cpp
    src/Maze.cpp
    src/QMLParser.cpp
    src/StructureBuilder.cpp
    src/SunCalculator.cpp
    src/AxisIndicator.cpp
    src/TextureManager.cpp
    src/InstancedMesh.cpp
    src/Raycaster.cpp
)

set(HEADERS
    src/Shader.h
    src/Camera.h
    src/Texture.h
    src/Mesh.h
    src/Maze.h
    src/QMLParser.h
    src/StructureBuilder.h
    src/SunCalculator.h
    src/AxisIndicator.h
    src/TextureManager.h
    src/InstancedMesh.h
    src/Raycaster.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        OpenGL::GL
        glfw
        GLEW::GLEW
)

# Include directories
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Copy shaders and assets to build directory
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/shaders DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)
