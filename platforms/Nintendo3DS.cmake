find_package(PkgConfig REQUIRED)

add_executable(RetroEngine ${RETRO_FILES})

set(RETRO_SUBSYSTEM "CTR" CACHE STRING "The subsystem to use")
if(NOT (RETRO_SUBSYSTEM STREQUAL "CTR"))
    message(FATAL_ERROR "RETRO_SUBSYSTEM must be set to CTR")
endif()
if(NOT GAME_STATIC)
    message(FATAL_ERROR "GAME_STATIC must be on")
endif()

set(RETRO_MOD_LOADER OFF CACHE BOOL "Disable the mod loader" FORCE)

pkg_check_modules(OGG ogg)

if(NOT OGG_FOUND)
    set(COMPILE_OGG TRUE)
    message(NOTICE "libogg not found, attempting to build from source")
else()
    message("found libogg")
    target_link_libraries(RetroEngine ${OGG_STATIC_LIBRARIES})
    target_link_options(RetroEngine PRIVATE ${OGG_STATIC_LDLIBS_OTHER})
    target_compile_options(RetroEngine PRIVATE ${OGG_STATIC_CFLAGS})
endif()

pkg_check_modules(THEORA theora theoradec)

if(NOT THEORA_FOUND)
    message("could not find libtheora, attempting to build manually")
    set(COMPILE_THEORA TRUE)
else()
    message("found libtheora")
    target_link_libraries(RetroEngine ${THEORA_STATIC_LIBRARIES})
    target_link_options(RetroEngine PRIVATE ${THEORA_STATIC_LDLIBS_OTHER})
    target_compile_options(RetroEngine PRIVATE ${THEORA_STATIC_CFLAGS})
endif()

# what the hell
find_program(PICASSO picasso HINTS "$ENV{DEVKITPRO}/tools/bin" REQUIRED)
find_program(BIN2S bin2s HINTS "$ENV{DEVKITPRO}/tools/bin" REQUIRED)
find_program(ARM_AS arm-none-eabi-as HINTS "$ENV{DEVKITARM}/bin" REQUIRED)

set(VSHADER_SRC "${CMAKE_CURRENT_SOURCE_DIR}/RSDKv5/RSDK/Graphics/CTR/vshader.v.pica")
set(VSHADER_BIN "${CMAKE_CURRENT_BINARY_DIR}/vshader.shbin")
set(VSHADER_ASM "${CMAKE_CURRENT_BINARY_DIR}/vshader_shbin.s")
set(VSHADER_HDR "${CMAKE_CURRENT_BINARY_DIR}/vshader_shbin.h")
set(VSHADER_OBJ "${CMAKE_CURRENT_BINARY_DIR}/vshader.shbin.o")

add_custom_command(
    OUTPUT "${VSHADER_BIN}" "${VSHADER_ASM}" "${VSHADER_HDR}" "${VSHADER_OBJ}"
    COMMAND "${PICASSO}" -o "${VSHADER_BIN}" "${VSHADER_SRC}"
    COMMAND "${BIN2S}" -a 4 -H "${VSHADER_HDR}" "${VSHADER_BIN}" > "${VSHADER_ASM}"
    COMMAND "${ARM_AS}" -march=armv6k -mcpu=mpcore -mfloat-abi=hard
            -o "${VSHADER_OBJ}" "${VSHADER_ASM}"
    DEPENDS "${VSHADER_SRC}"
)

set_source_files_properties("${VSHADER_OBJ}" PROPERTIES
    EXTERNAL_OBJECT TRUE
    GENERATED TRUE
)

target_include_directories(RetroEngine PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_sources(RetroEngine PRIVATE "${VSHADER_HDR}" "${VSHADER_OBJ}")

target_compile_options(RetroEngine PRIVATE -Ofast)
#target_compile_definitions(RetroEngine PRIVATE RETRO_DISABLE_LOG=0)
target_link_libraries(RetroEngine citro3d ctru m)

set(PLATFORM 3DS)
ctr_create_3dsx(RetroEngine)
