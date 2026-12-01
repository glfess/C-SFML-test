cmake_minimum_required(VERSION 3.15)
project(SFML-Test VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

include(FetchContent)

FetchContent_Declare(SFML
	GIT_REPOSITORY https://github.com/SFML/SFML.git
	GIT_TAG 3.0.1
	GIT_SHALLOW ON
	EXCLUDE_FROM_ALL
	SYSTEM
)

FetchContent_MakeAvailable(SFML)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS source/*.cpp)
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS source/Include/*.h source/Include/*.hpp)

add_executable(SFML-Test ${SOURCES} ${HEADERS})

target_link_libraries(SFML-Test PRIVATE 
    SFML::Graphics
    SFML::Window
    SFML::System
)

if(MSVC)
    target_compile_options(SFML-Test PRIVATE /W4)
else()
    target_compile_options(SFML-Test PRIVATE -Wall -Wextra)
endif()

target_include_directories(SFML-Test PRIVATE 
    source/Include
)

add_custom_command(TARGET SFML-Test POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:SFML-Test>/resources
)

install(TARGETS SFML-Test DESTINATION bin)
install(DIRECTORY resources/ DESTINATION bin/resources)
install(DIRECTORY source/Include/ DESTINATION include)
