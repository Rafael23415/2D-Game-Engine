cmake_minimum_required(VERSION 3.25)
project(Engineering2D LANGUAGES C CXX)
 
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# --- Dependencies ---------------------------------------------------------

find_package(OpenGL REQUIRED)
find_package(SDL3 3.4 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)

# --- Application ----------------------------------------------------------
add_executable(${PROJECT_NAME}
        src/main.cpp
        src/TestActor.h src/TestActor.cpp
        src/Floor.h src/Floor.cpp
        src/Background.h src/Background.cpp
        src/Core/Scene.h src/Core/Scene.cpp
        src/Core/PhysicsWorld.h src/Core/PhysicsWorld.cpp
        src/Core/PhysicsBody.h src/Core/PhysicsBody.cpp
        src/Core/Renderer.h src/Core/Renderer.cpp
        src/Core/InputManager.h src/Core/InputManager.cpp
        src/Core/TextureManager.h src/Core/TextureManager.cpp 
        src/Core/Actor.h src/Core/Actor.cpp
        src/Core/Animator.h src/Core/Animator.cpp
        src/Math/Vector2D.h src/Math/Vector2D.cpp
        src/Math/Vector2DInt.h src/Math/Vector2DInt.cpp
        src/Math/Transform.h src/Math/Transform.cpp
        src/Math/UnitsConvertion.h
        src/Debug/Debug.h
        src/External/stb_image.cpp
        src/Shaders/Vertex.shader src/Shaders/Fragment.shader 
)

target_include_directories(${PROJECT_NAME} PRIVATE src/Core src/Math src/Debug src/External)

target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3 glad::glad glm::glm box2d::box2d OpenGL::GL)


if (MSVC)
   target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
   target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

option(ENGINE_ENABLE_ASAN "Build with AddressSanitizer" OFF)
if (ENGINE_ENABLE_ASAN)
    if (MSVC)
        # /RTC (on by default in Debug) is incompatible with /fsanitize=address.
        string(REGEX REPLACE "/RTC[^ ]*" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
        add_compile_options(/fsanitize=address /Zi)
        add_link_options(/INCREMENTAL:NO)
    else()
        add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address)
    endif()
endif()

  
# --- Assets ---------------------------------------------------------------

if (EXISTS ${CMAKE_SOURCE_DIR}/assets)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets)
else()
    message(FATAL_ERROR "No assets folder, assets will not be copied")
endif()

# --- Shaders --------------------------------------------------------------

if (EXISTS ${CMAKE_SOURCE_DIR}/src/Shaders)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/src/Shaders
            $<TARGET_FILE_DIR:${PROJECT_NAME}>/src/Shaders)
else()
    message(FATAL_ERROR "No src/Shaders folder, shaders will not be copied")
endif()

# --- IDE settings ---------------------------------------------------------
# Run from the executable's folder inside the IDEs, so "assets/..." is found
set_target_properties(${PROJECT_NAME} PROPERTIES
  VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
  XCODE_SCHEME_WORKING_DIRECTORY "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
