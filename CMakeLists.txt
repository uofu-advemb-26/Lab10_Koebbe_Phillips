# == DO NEVER EDIT THE NEXT LINES for Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
if (DEFINED PICO_SDK_PATH)
# Already defined, e.g. -D flag
elseif (DEFINED ENV{PICO_SDK_PATH})
# Defined in an environment variable
    set(PICO_SDK_PATH $ENV{PICO_SDK_PATH})
else()
# Use the submodule
    set(PICO_SDK_PATH lib/pico-sdk)
endif()

if (DEFINED FREERTOS_PATH)
# Already defined, e.g. -D flag
elseif(DEFINED ENV{FREERTOS_PATH})
# Defined in an environment variable
    set(FREERTOS_PATH $ENV{FREERTOS_PATH})
else()
# Default use the submodule.
    set(FREERTOS_PATH lib/freertos)
endif()
if (DEFINED UNITY_PATH)
# Already defined, e.g. -D flag
elseif(DEFINED ENV{UNITY_PATH})
# Defined in an environment variable
    set(UNITY_PATH $ENV{UNITY_PATH})
else()
    set(UNITY_PATH ${CMAKE_CURRENT_SOURCE_DIR}/lib/unity)
endif()

if (DEFINED PICO_EXTRAS_PATH)
# Already defined, e.g. -D flag
elseif(DEFINED ENV{PICO_EXTRAS_PATH})
# Defined in an environment variable
    set(PICO_EXTRAS_PATH $ENV{PICO_EXTRAS_PATH})
else()
# Default to the submodule. This must be absolute, since the pico-extras import
# script resolves relative paths against the build directory.
    set(PICO_EXTRAS_PATH ${CMAKE_CURRENT_LIST_DIR}/lib/pico-extras)
endif()

if(DEFINED ENV{OPENOCD_PATH})
    set(OPENOCD_PATH $ENV{OPENOCD_PATH})
endif()

# ====================================================================================
cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# This sets the variant of the board. We are using the pico_w
set(PICO_BOARD pico_w CACHE STRING "Board type")

# This imports the Pico SDK (must be included before the project)
include(${PICO_SDK_PATH}/pico_sdk_init.cmake)

# This imports pico-extras, which provides pico_sleep (must be included before the project)
include(${PICO_EXTRAS_PATH}/external/pico_extras_import.cmake)

# This imports the library configuration for FreeRTOS
include(${FREERTOS_PATH}/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake)

# This defines your project name, you can name it anything you want.
project(myproject C CXX ASM)

# These are some macros from the pico SDK that do some setup.
pico_sdk_init()

# This sets a preprocessor value for use in our code.
add_compile_definitions(
    configNUMBER_OF_CORES=1
    PICO_ENTER_USB_BOOT_ON_EXIT=1
    )

# This is where your project header files are located.
include_directories(${CMAKE_CURRENT_LIST_DIR}/include)

# The main executable is defined inside the src directory.
add_subdirectory(src)

# The test configuration is inside the test directory.
get_filename_component(lab_unity_dir "${UNITY_PATH}" ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(lab_build_testing_default OFF)
if(EXISTS "${lab_unity_dir}/src/unity.c")
    set(lab_build_testing_default ON)
endif()
option(BUILD_TESTING "Build the Unity test firmware" ${lab_build_testing_default})
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(test)
endif()
