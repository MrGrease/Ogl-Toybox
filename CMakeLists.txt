cmake_minimum_required(VERSION 3.20)

project(OGLToy)

set(CMAKE_CXX_STANDARD 17)

set(SRC_FILES
    src/AssetTypes/AudioGuids.cpp
    src/AssetTypes/AudioSource.cpp
    src/AssetTypes/importedModel.cpp

    src/Camera/FlyCamera.cpp
    src/Camera/OrbitCamera.cpp

    src/MemoryManagers/assetManager.cpp
    src/MemoryManagers/linearAllocator.cpp

    src/Mesh/sphere.cpp
    src/Mesh/torus.cpp

    src/Scenes/AudioPlayground.cpp
    src/Scenes/FirstShadows.cpp
    src/Scenes/modelCarousel.cpp
    src/Scenes/ShadedTorus.cpp
    src/Scenes/SoftShadows.cpp
    src/Scenes/solarSystem.cpp
    src/Scenes/SecondShadows.cpp
    src/Scenes/CubeMaps.cpp)

add_executable(${PROJECT_NAME} main.cpp ${SRC_FILES})

target_include_directories(${PROJECT_NAME} PUBLIC 
	${PROJECT_SOURCE_DIR}/include
	${PROJECT_SOURCE_DIR}/external/include
)

target_link_directories(${PROJECT_NAME} PRIVATE
	${PROJECT_SOURCE_DIR}/external/lib
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_SOURCE_DIR}/external/lib/glfw3.lib
    ${PROJECT_SOURCE_DIR}/external/lib/glew32.lib
    ${PROJECT_SOURCE_DIR}/external/lib/soil2-debug.lib
    opengl32
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${PROJECT_SOURCE_DIR}/glew32.dll
    $<TARGET_FILE_DIR:${PROJECT_NAME}>
)

set(ASSETS_DIR "${CMAKE_SOURCE_DIR}/assets")

target_compile_definitions(${PROJECT_NAME}
    PRIVATE ASSETS_DIR="${ASSETS_DIR}"
)