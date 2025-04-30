
# Should do stuff only if
#
# DEFINED ENV{PICO_SDK_PATH}
#
# PRESETS to be defined :
# TARGET_VENDOR__RASPBERRY_PI is defined (value : "rpi")
# TARGET_PLATFORM__PICO is defined (value : "rp2040", "rp2350")
# TARGET_BOARD__PICO is defined (value : "pico1", "pico1w", "pico2", "pico2w")
#   board should be coherent with TARGET_PLATFORM__PICO
#   when using other boards, create a preset
#
#
if (
    DEFINED TARGET_VENDOR__RASPBERRY_PI
    AND DEFINED TARGET_PLATFORM__PICO
)
    if (NOT DEFINED ENV{PICO_SDK_PATH})
        message (FATAL_ERROR "SDK location was not specified. Please set PICO_SDK_PATH.\n${CMAKE_PROJECT_NAME}--${TARGET_VENDOR__RASPBERRY_PI}-${TARGET_PLATFORM__PICO}-${TARGET_BOARD__PICO}\n")
    endif()

    # =====================================================================
    # BEGIN : Setup variables for the toolchain -- PRIOR to toolchain stuff
    # =====================================================================
    #
    if ("pico1" STREQUAL ${TARGET_BOARD__PICO})
        set (PICO_BOARD "pico")
    elseif ("pico2" STREQUAL ${TARGET_BOARD__PICO})
        set (PICO_BOARD ${TARGET_BOARD__PICO})
    endif()

    set(PICO_NO_UF2 "1")
    set(PICO_NO_PICOTOOL "1")
    #
    # ---------------------------------------------------------------------

    # simili pico_sdk_import.cmake
    get_filename_component(PICO_SDK_PATH "$ENV{PICO_SDK_PATH}" REALPATH BASE_DIR "${CMAKE_BINARY_DIR}")
    if (NOT EXISTS ${PICO_SDK_PATH})
        message(FATAL_ERROR "Directory '${PICO_SDK_PATH}' not found")
    endif ()

    set(PICO_SDK_INIT_CMAKE_FILE ${PICO_SDK_PATH}/pico_sdk_init.cmake)
    if (NOT EXISTS ${PICO_SDK_INIT_CMAKE_FILE})
        message(FATAL_ERROR "Directory '${PICO_SDK_PATH}' does not appear to contain the Raspberry Pi Pico SDK")
    endif ()

    set(PICO_SDK_PATH ${PICO_SDK_PATH} CACHE PATH "Path to the Raspberry Pi Pico SDK" FORCE)

    include(${PICO_SDK_INIT_CMAKE_FILE})

    # DO NOT use pico_extras_import_optional.cmake

    # Main CMakeLists.txt
    # If you want debug output from USB (pass -DPICO_STDIO_USB=1) this ensures you don't lose any debug output while USB is set up
    if (NOT DEFINED PICO_STDIO_USB_CONNECT_WAIT_TIMEOUT_MS)
        set(PICO_STDIO_USB_CONNECT_WAIT_TIMEOUT_MS 3000)
    endif()
endif()
