cmake_minimum_required(VERSION 3.16)
project(SDL3App C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)

# For single-config generators (Ninja, Makefiles), default to Debug to enable -g
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_GENERATOR MATCHES "Visual Studio" AND NOT CMAKE_GENERATOR MATCHES "Xcode")
	set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Choose the type of build." FORCE)
endif()

# Ensure debug flags are present for non-MSVC toolchains in Debug builds
if(NOT MSVC)
	set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -g" CACHE STRING "C debug flags" FORCE)
	set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g" CACHE STRING "C++ debug flags" FORCE)
endif()

# Add SDL3 submodule
add_subdirectory(external/SDL)

set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/external/imgui")

# Add ImGui (if present as submodule)
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
	${IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp 
)

add_library(imgui STATIC ${IMGUI_SOURCES})

target_include_directories(imgui PUBLIC 
    ${IMGUI_DIR} 
    ${IMGUI_DIR}/backends
)

file(GLOB_RECURSE SRC_CPP_FILES "${CMAKE_SOURCE_DIR}/src/*.cpp")
set(SRC_FILES ${SRC_CPP_FILES})
if(EXISTS "${CMAKE_SOURCE_DIR}/src/main.cpp")
	list(APPEND SRC_FILES "${CMAKE_SOURCE_DIR}/src/main.cpp")
endif()


add_executable(SDL3App ${SRC_FILES})
target_link_libraries(SDL3App PUBLIC SDL3::SDL3 imgui)
target_link_libraries(imgui PUBLIC SDL3::SDL3)

if (WIN32)
	add_custom_command(TARGET SDL3App POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			$<TARGET_FILE:SDL3::SDL3>
			$<TARGET_FILE_DIR:SDL3App>
	)
endif()
