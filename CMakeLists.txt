cmake_minimum_required(VERSION 3.28)

project(Engine3D
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)

# Biblioteca da engine
add_library(Engine3DLib
    src/SDL2App.cpp
    src/Vector4D.cpp
    src/Matrix4x4.cpp
    src/Mesh.cpp
    src/Model3D.cpp
    src/Transform.cpp
    src/Camera.cpp
    src/Object.cpp
    src/Scene.cpp
    src/Renderer3D.cpp
    src/Engine.cpp
)

target_include_directories(Engine3DLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(Engine3DLib PUBLIC
    SDL2::SDL2
)

# Aplicação principal
add_executable(Engine3D
    src/main.cpp
)

target_link_libraries(Engine3D PRIVATE
    Engine3DLib
)

# Testes
add_executable(Vector4DTests
    tests/Vector4DTests.cpp
)

add_executable(MeshTests
    tests/MeshTests.cpp    
)

add_executable(Matrix4x4Tests
    tests/Matrix4x4Tests.cpp
)

target_link_libraries(Vector4DTests PRIVATE
    Engine3DLib
)

target_link_libraries(MeshTests PRIVATE
    Engine3DLib
)

target_link_libraries(Matrix4x4Tests PRIVATE
    Engine3DLib
)

# Comando personalizado
add_custom_target(test
    COMMAND Vector4DTests
    DEPENDS Vector4DTests

    COMMAND MeshTests
    DEPENDS MeshTests

    COMMAND Matrix4x4Tests
    DEPENDS Matrix4x4Tests

    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)