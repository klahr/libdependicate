cmake_minimum_required (VERSION 3.15)
project (tests
	VERSION
	0.1.0
	DESCRIPTION
	"libdependicate Tests"
	LANGUAGES
	CXX
)

add_compile_options(-Wall -Wextra -pedantic -std=c++20 -g)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/.. ${CMAKE_CURRENT_BINARY_DIR}/libdependicate)

add_executable(${PROJECT_NAME}
	api_test.cc
	config_test.cc
	main.cc
	package_test.cc
	semver_test.cc
	uri_test.cc
)

target_link_libraries(${PROJECT_NAME} PRIVATE dependicate -lunit-check)

include_directories(
	${CMAKE_CURRENT_SOURCE_DIR}/../include
	${CMAKE_CURRENT_SOURCE_DIR}/../src
)

add_dependencies(${PROJECT_NAME} dependicate)

