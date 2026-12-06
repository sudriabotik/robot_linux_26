cmake_minimum_required(VERSION 3.10.0)
project(robot_linux VERSION 0.1.0 LANGUAGES C)

option(DEBUG "enable compiler debug flags and a DEBUG preprocessor definition" OFF)

message("\n## C structures box library\n")

set(CMAKE_MESSAGE_LOG_LEVEL "DEBUG")
set(ROBOT_LINUX_COMPILER_FLAGS "-Wall -Wextra -Wno-unused-parameter -u _printf_float")
if (DEBUG)
	message("\n###############################\n### debugging configuration ###\n###############################\n")
	# not to be mistaken with ROBOT_LINUX_COMPILER_FLAGS
	set(ROBOT_LINUX_COMPILER_FLAGS_VARIABLE "-g")
else()
	message("\n###############################\n### release   configuration ###\n###############################\n")
	# not to be mistaken with ROBOT_LINUX_COMPILER_FLAGS
	set(ROBOT_LINUX_COMPILER_FLAGS_VARIABLE "")
endif()
set(CMAKE_C_FLAGS  "${CMAKE_C_FLAGS} ${ROBOT_LINUX_COMPILER_FLAGS_VARIABLE} ${ROBOT_LINUX_COMPILER_FLAGS}")
message("compiler flags : ${CMAKE_C_FLAGS}")

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

set(CMAKE_PROJECT_NAME robot_linux)
add_executable(${CMAKE_PROJECT_NAME} STATIC)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/inc/
)


target_sources(${CMAKE_PROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/src/main.c
)

