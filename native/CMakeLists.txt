cmake_minimum_required(VERSION 3.16)
project(prism_native C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig QUIET)

set(PRISM_HAVE_JPEG 0)
set(PRISM_HAVE_WEBP 0)
set(PRISM_HAVE_TIFF 0)

set(PRISM_LINK_LIBS "")
set(PRISM_INC_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/include")

if(PkgConfig_FOUND)
    pkg_check_modules(LIBJPEG QUIET libjpeg)
    if(NOT LIBJPEG_FOUND)
        pkg_check_modules(LIBJPEG QUIET libturbojpeg)
    endif()
    if(LIBJPEG_FOUND)
        set(PRISM_HAVE_JPEG 1)
        list(APPEND PRISM_INC_DIRS ${LIBJPEG_INCLUDE_DIRS})
        list(APPEND PRISM_LINK_LIBS ${LIBJPEG_LINK_LIBRARIES})
    endif()

    pkg_check_modules(LIBWEBP QUIET libwebp)
    if(LIBWEBP_FOUND)
        set(PRISM_HAVE_WEBP 1)
        list(APPEND PRISM_INC_DIRS ${LIBWEBP_INCLUDE_DIRS})
        list(APPEND PRISM_LINK_LIBS ${LIBWEBP_LINK_LIBRARIES})
    endif()

    pkg_check_modules(LIBTIFF QUIET libtiff-4)
    if(LIBTIFF_FOUND)
        set(PRISM_HAVE_TIFF 1)
        list(APPEND PRISM_INC_DIRS ${LIBTIFF_INCLUDE_DIRS})
        list(APPEND PRISM_LINK_LIBS ${LIBTIFF_LINK_LIBRARIES})
    endif()
endif()

message(STATUS "Prism Native Codecs: JPEG=${PRISM_HAVE_JPEG}, WebP=${PRISM_HAVE_WEBP}, TIFF=${PRISM_HAVE_TIFF}")

add_library(prism_native SHARED
    bindings/prism_native_shim.c
)

target_include_directories(prism_native PUBLIC ${PRISM_INC_DIRS})
target_compile_definitions(prism_native PRIVATE
    PRISM_HAVE_JPEG=${PRISM_HAVE_JPEG}
    PRISM_HAVE_WEBP=${PRISM_HAVE_WEBP}
    PRISM_HAVE_TIFF=${PRISM_HAVE_TIFF}
)
target_link_libraries(prism_native PRIVATE ${PRISM_LINK_LIBS})

enable_testing()
add_executable(prism_native_test tests/prism_native_test.c)
target_include_directories(prism_native_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_definitions(prism_native_test PRIVATE
    PRISM_HAVE_JPEG=${PRISM_HAVE_JPEG}
    PRISM_HAVE_WEBP=${PRISM_HAVE_WEBP}
    PRISM_HAVE_TIFF=${PRISM_HAVE_TIFF}
)
target_link_libraries(prism_native_test PRIVATE prism_native)

add_test(NAME prism_native_abi_test COMMAND prism_native_test)
