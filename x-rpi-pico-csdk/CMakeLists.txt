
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
    # Initialize the SDK
    pico_sdk_init()

    add_compile_options(-Wall
            -Wno-format          # int != int32_t as far as the compiler is concerned because gcc has int32_t as long int
            -Wno-unused-function # we have some for the docs that aren't called
            )
    if (CMAKE_C_COMPILER_ID STREQUAL "GNU")
        add_compile_options(-Wno-maybe-uninitialized)
    endif()

    # now it begins
    set(BINARY ${CMAKE_PROJECT_NAME}--${TARGET_VENDOR__RASPBERRY_PI}-${TARGET_PLATFORM__PICO}-${TARGET_BOARD__PICO})

    # BEGIN of all raspberry pico sdk stuff here
    # END of all raspberry pico sdk stuff here

    # QUESTION : how to define the various libraries ?
    # for each library :
    # * How to define the include directory, to be used with target_include_directories(...)
    # * How to define the source files, to be used with set(SOURCES ...)

    # FOR NOW : all variables are defined manually
    set(SOURCES
        src/__main__.cpp
        ../lib-ext/AnimatedValues/src/AnimatedBool.cpp
    ) # etc

    add_executable(${BINARY} ${SOURCES})

    target_include_directories(
        ${BINARY} PUBLIC
        # platform independant code
        ## lib-ext -- in order of dependency
        ../lib-ext/AnimatedValues/include
        ../lib-ext/ucdevices/include
        ../lib-ext/IoPins/include
        ## main code
        ../include

        # platform dependant code
        ## lib-ext -- in order of dependency
        ## main code
        ./include
    )

    # pull in common dependencies
    target_link_libraries(${BINARY} pico_stdlib)

    if (PICO_CYW43_SUPPORTED)
        target_link_libraries(${BINARY} pico_cyw43_arch_none)
    endif()

    # create map/bin/hex file etc.
    pico_add_extra_outputs(${BINARY})


    # === Add clang-format tasks ===
    file(GLOB_RECURSE FORMATTABLE_SOURCES
           ./include/*.hpp
           ./src/*.cpp
           # ${PROJECT_SOURCE_DIR}/src-tests/*.cpp
    )

    # Custom targets for pretty printing the sources (check and perform)
    add_custom_target(check-prettier
        COMMAND clang-format
        --verbose
        --dry-run
        --style=file
        ${FORMATTABLE_SOURCES}
    )
    add_custom_target(prettier
        COMMAND clang-format
        --verbose
        -i
        --style=file
        ${FORMATTABLE_SOURCES}
    )

    # Linter
    add_custom_target(lint
        COMMAND clang-tidy-19
        ${FORMATTABLE_SOURCES}
        DEPENDS prettier refresh-compile-db
    )

endif()
