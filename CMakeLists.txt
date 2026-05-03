cmake_minimum_required(VERSION 3.10)
project(NGraphics VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Platform detection
if(ANDROID)
    set(NGFX_PLATFORM "Android")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(NGFX_PLATFORM "Linux")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(NGFX_PLATFORM "Windows")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(NGFX_PLATFORM "Darwin")
else()
    message(WARNING "Unknown platform – build may fail")
endif()
message(STATUS "Building for platform: ${NGFX_PLATFORM}")

option(NGFX_BUILD_SHARED "Build shared library" ON)
option(NGFX_BUILD_SOFTWARE_BACKEND "Include software backend" ON)

if(NGFX_BUILD_SHARED)
    add_library(ngraphics SHARED)
else()
    add_library(ngraphics STATIC)
endif()

# Core sources
set(NGRAPHICS_CORE_SOURCES
    ngfx_dispatch.c
    ngfx_instance.c
    ngfx_device.c
    ngfx_queue.c
    ngfx_command.c
    ngfx_pipeline.c
    ngfx_renderpass.c
    ngfx_framebuffer.c
    ngfx_buffer.c
    ngfx_image.c
    ngfx_sync.c
)

# Software backend
if(NGFX_BUILD_SOFTWARE_BACKEND)
    set(NGRAPHICS_SOFTWARE_SOURCES
        swr_device.c
        swr_queue.c
        swr_command.c
        swr_pipeline.c
        swr_rasterizer.c
        swr_common.c
    )
    foreach(file ${NGRAPHICS_SOFTWARE_SOURCES})
        if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${file})
            list(APPEND NGRAPHICS_CORE_SOURCES ${file})
        else()
            message(WARNING "Software file ${file} not found – skipping")
        endif()
    endforeach()
endif()

# Platform source
set(PLATFORM_SOURCE "")
if(NGFX_PLATFORM STREQUAL "Android")
    set(PLATFORM_SOURCE platform_android.c)
elseif(NGFX_PLATFORM STREQUAL "Linux")
    set(PLATFORM_SOURCE platform_x11.c)
elseif(NGFX_PLATFORM STREQUAL "Windows")
    set(PLATFORM_SOURCE platform_win32.c)
elseif(NGFX_PLATFORM STREQUAL "Darwin")
    set(PLATFORM_SOURCE platform_cocoa.c)
endif()

if(PLATFORM_SOURCE AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${PLATFORM_SOURCE})
    list(APPEND NGRAPHICS_CORE_SOURCES ${PLATFORM_SOURCE})
elseif(PLATFORM_SOURCE)
    # Create an empty stub to avoid linker errors
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/empty_platform.c
        "// Empty platform stub\n"
        "#include \"ngraphics_platform.h\"\n"
    )
    list(APPEND NGRAPHICS_CORE_SOURCES ${CMAKE_CURRENT_BINARY_DIR}/empty_platform.c)
endif()

# Optional utility files
set(NGRAPHICS_UTIL_SOURCES
    ngfx_math.c
    ngfx_memory.c
    ngfx_log.c
)
foreach(file ${NGRAPHICS_UTIL_SOURCES})
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${file})
        list(APPEND NGRAPHICS_CORE_SOURCES ${file})
    endif()
endforeach()

target_sources(ngraphics PRIVATE ${NGRAPHICS_CORE_SOURCES})
target_include_directories(ngraphics PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(ngraphics PRIVATE NGFX_EXPORTS)

if(ANDROID)
    target_link_libraries(ngraphics log)
endif()

target_compile_options(ngraphics PRIVATE -Wall -Wextra)

include(GNUInstallDirs)
install(TARGETS ngraphics
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES ngraphics.h ngraphics_platform.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})