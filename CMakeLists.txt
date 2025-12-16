cmake_minimum_required(VERSION 3.26)
# Configurando o padrão c++
set(CMAKE_CXX_STANDARD 17)

# Configurando o nome e executável do projeto
set(PROJECT_NAME "tp1-pong")
project(${PROJECT_NAME})

find_package(SDL2 2.32.2 EXACT REQUIRED)

#find_package(GLEW REQUIRED)

set(GLEW_ROOT "C:/Program Files/GLEW")

set(GLEW_INCLUDE_DIRS "${GLEW_ROOT}/include")
set(GLEW_LIBRARIES       "${GLEW_ROOT}/lib/Release/x64/glew32.lib")

include_directories(${GLEW_INCLUDE_DIRS})

#---------------

add_executable(${PROJECT_NAME}
        Source/Main.cpp
        Source/Math.cpp
        Source/Math.h
        Source/Random.cpp
        Source/Random.h
        Source/Renderer/Renderer.cpp
        Source/Renderer/Renderer.h
        Source/Game.cpp
        Source/Game.h
        Source/Renderer/Shader.cpp
        Source/Renderer/Shader.h
        Source/Renderer/VertexArray.h
        Source/Renderer/VertexArray.cpp
        Source/Actors/Actor.cpp
        Source/Actors/Actor.h
        Source/Actors/Paddle.cpp
        Source/Actors/Paddle.h
        Source/Actors/Ball.cpp
        Source/Actors/Ball.h)

#target_link_libraries(${PROJECT_NAME} PRIVATE GLEW::GLEW SDL2::SDL2)
#target_link_libraries(${PROJECT_NAME} PRIVATE ${GLEW_LIBRARIES} ${SDL2_LIBRARIES})
target_link_libraries(${PROJECT_NAME} PRIVATE ${GLEW_LIBRARIES} ${SDL2_LIBRARIES} opengl32)
