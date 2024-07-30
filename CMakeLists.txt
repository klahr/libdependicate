cmake_minimum_required (VERSION 3.15)
project (dependicate
	VERSION
	0.1.0
	DESCRIPTION
	"libdependicate"
	LANGUAGES
	CXX
)

add_compile_options(-Wall -Wextra -pedantic -std=c++20 -g)

set(CMAKE_INSTALL_PREFIX /usr CACHE PATH "Install path prefix." FORCE)

add_library(${PROJECT_NAME} SHARED
	src/cmdexecutor.cc
	src/config.cc
	src/database.cc
	src/dependencyresolver.cc
	src/err.cc
	src/file.cc
	src/filesystem.cc
	src/gitsource.cc
	src/logging.cc
	src/package.cc
	src/packagelock.cc
	src/dependicate.cc
	src/semver.cc
	src/str.cc
	src/uri.cc
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE -lgit2 -lstdc++ -lyaml-cpp)

set_target_properties(${PROJECT_NAME} PROPERTIES
	LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/lib
)

include_directories(
	include
)

install(DIRECTORY include/dependicate/ DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dependicate FILES_MATCHING PATTERN "*.h")
install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION ${CMAKE_INSTALL_PREFIX}/lib PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_PREFIX}/include)

add_custom_target(uninstall COMMAND rm -rf ${CMAKE_INSTALL_PREFIX}/include/dependicate; rm -rf ${CMAKE_INSTALL_PREFIX}/lib/libdependicate*)
