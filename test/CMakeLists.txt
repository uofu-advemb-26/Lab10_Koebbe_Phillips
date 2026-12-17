if(NOT EXISTS "${lab_unity_dir}/src/unity.c" OR NOT EXISTS "${lab_unity_dir}/src/unity.h")
    message(FATAL_ERROR
        "Unity sources were not found at '${lab_unity_dir}'. "
        "Set UNITY_PATH to a local Unity checkout or configure with -DBUILD_TESTING=OFF.")
endif()

add_library(unity "${lab_unity_dir}/src/unity.c")
target_compile_definitions(unity PUBLIC UNITY_INCLUDE_CONFIG_H)
target_include_directories(unity PUBLIC "${lab_unity_dir}/src" "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(mytest test.c unity_config.c)
target_link_libraries(mytest PRIVATE
  pico_stdlib
  hardware_sleep
  pico_async_context_freertos
  FreeRTOS-Kernel-Heap4
  unity
)

# Modify the below lines to enable/disable output over UART/USB.
# These are mutually exclusive, only set one.
pico_enable_stdio_uart(mytest 1)
pico_enable_stdio_usb(mytest 0)

# This will speed up the simulation, since data won't be copied from the flash controller.
# It does make the binary non-persistent on a real microcontroller.
# pico_set_binary_type(mytest no_flash)

find_program(RENODE renode
# This is extra stuff so it can find the mac installation paths.
 NAMES macos_run.command Renode.exe
 PATHS /Applications/Renode.app/Contents/MacOS)

set(RENODE_FLAGS
  --disable-xwt
  --port -2
  --pid-file renode.pid
  --console
  )

add_test(NAME simulate_mytest COMMAND
    ${RENODE}
     ${RENODE_FLAGS}
    -e "$ELF=@$<TARGET_FILE:mytest>; $WORKING=@${CMAKE_SOURCE_DIR}; include @${CMAKE_SOURCE_DIR}/test/simulate.resc; start"
    )


find_program(OPENOCD openocd)
find_program(PICOTOOL picotool)

add_custom_target(flash_test ${PICOTOOL} load -f $<TARGET_FILE:mytest> DEPENDS mytest)
add_custom_target(openocd_test ${OPENOCD} -s ${OPENOCD_PATH} -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c 'adapter speed 5000' -c 'program "$<TARGET_FILE:mytest>" verify reset exit' DEPENDS mytest)

