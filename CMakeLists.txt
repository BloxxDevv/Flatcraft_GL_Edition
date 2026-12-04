cmake_minimum_required(VERSION 4.1)

project(Flatcraft LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF)

FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
)

FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.3
)

FetchContent_MakeAvailable(
        glfw
)

FetchContent_MakeAvailable(
        glm
)

find_package(OpenGL REQUIRED)

add_executable(Flatcraft
        glad/glad.c
        glad/glad.h
        glad/khrplatform.h
        src/Flatcraft.cpp
        src/logger/Logger.cpp
        src/logger/Logger.h
        src/engine/render/Shaders.cpp
        src/engine/render/Shaders.h
        src/engine/files/FileReader.cpp
        src/engine/files/FileReader.h
        src/engine/render/Tessellator.cpp
        src/engine/render/Tessellator.h
        src/engine/render/Textures.cpp
        src/engine/render/Textures.h
        src/engine/files/png/PNGParser.cpp
        src/engine/files/png/PNGParser.h
        src/util/Util.h
        src/engine/files/png/Inflater.cpp
        src/engine/files/png/Inflater.h
        src/engine/files/png/Huffman.cpp
        src/engine/files/png/Huffman.h
        src/engine/files/png/BitReader.cpp
        src/engine/files/png/BitReader.h
        src/engine/files/png/PngFilterHandler.cpp
        src/engine/files/png/PngFilterHandler.h
        src/game/blocks/Block.cpp
        src/game/blocks/Block.h
        src/game/world/World.cpp
        src/game/world/World.h
        src/game/world/worldgen/Worldgen.cpp
        src/game/world/worldgen/Worldgen.h
        src/game/world/Chunk.cpp
        src/game/world/Chunk.h
        src/game/world/WorldRenderer.cpp
        src/game/world/WorldRenderer.h
        src/game/player/Player.cpp
        src/game/player/Player.h
        src/game/player/InputHandler.cpp
        src/game/player/InputHandler.h
        src/game/player/Keys.h
        src/game/phys/AABB.cpp
        src/game/phys/AABB.h
)

target_include_directories(Flatcraft PRIVATE ${CMAKE_SOURCE_DIR})

target_link_libraries(Flatcraft PRIVATE glfw OpenGL::GL glm::glm)

add_custom_target(copy_assets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/assets
)

add_dependencies(Flatcraft copy_assets)

if(MINGW)
    get_filename_component(MINGW_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)
    add_custom_command(TARGET Flatcraft POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MINGW_BIN}/libstdc++-6.dll"
            "${MINGW_BIN}/libgcc_s_seh-1.dll"
            "${MINGW_BIN}/libwinpthread-1.dll"
            "$<TARGET_FILE_DIR:Flatcraft>"
            VERBATIM)
endif()