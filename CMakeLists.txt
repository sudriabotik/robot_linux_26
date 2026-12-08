cmake_minimum_required(VERSION 3.10.0)
project(robot_linux VERSION 0.1.0 LANGUAGES C)

option(DEBUG "enable compiler debug flags and a DEBUG preprocessor definition" OFF)

message("\n## ROBOT LINUX 26\n")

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
add_executable(${CMAKE_PROJECT_NAME})


# Add subdirectories of CMake dependencies

add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/C_structures_box/)
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/lib_robot_2/)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/inc/
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/
	${CMAKE_CURRENT_LIST_DIR}/canopen_od/

	${CSB_INCLUDE_DIRECTORIES}
	${LR_INCLUDE_DIRECTORIES}
)

set(CANOPEN_SOURCES 
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CO_driver.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CO_epoll_interface.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CO_error.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CO_storageLinux.c

	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/CANopen.c

	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/storage/CO_storage.c

	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_Emergency.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_fifo.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_HBconsumer.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_NMT_Heartbeat.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_Node_Guarding.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_ODinterface.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_PDO.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_SDOclient.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_SDOserver.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_SYNC.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/CO_TIME.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/301/crc16-ccitt.c

	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/303/CO_LEDs.c

	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/304/CO_GFC.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/304/CO_SRDO.c

	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/305/CO_LSSmaster.c
	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/305/CO_LSSslave.c

	${CMAKE_CURRENT_LIST_DIR}/CANopenLinux/CANopenNode/309/CO_gateway_ascii.c

)

target_sources(${CMAKE_PROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/src/main.c
	${CMAKE_CURRENT_LIST_DIR}/src/canopen_manager.c

	${CANOPEN_SOURCES}
	${CMAKE_CURRENT_LIST_DIR}/canopen_od/OD.c

)


