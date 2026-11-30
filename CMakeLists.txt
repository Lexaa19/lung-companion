cmake_minimum_required(VERSION 3.12.4)
project(lung_companion C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The program is written to bin/main
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# SDL2 draws the simulator window on the PC
find_package(SDL2 REQUIRED)

# LVGL itself (git submodule), configured by lv_conf.h in this folder
add_subdirectory(lvgl)
target_include_directories(lvgl PUBLIC ${PROJECT_SOURCE_DIR} ${SDL2_INCLUDE_DIRS})

# ---------------------------------------------------------------------------
# Your source files. When you add a new .c file, add it to this list.
# ---------------------------------------------------------------------------
set(APP_SOURCES
    src/main.c
    src/hal/hal.c
    src/mouse_cursor_icon.c
    src/app/app.c
)

set(APP_LIBS lvgl lvgl::examples lvgl::demos lvgl::thorvg ${SDL2_LIBRARIES} m pthread)

# ---------------------------------------------------------------------------
# LVGL Pro Editor project: the screens you design visually live in ui/.
# When the Editor has exported its C code there (with its own CMakeLists.txt),
# it is compiled as the "lib-ui" library and linked into the app.
# ---------------------------------------------------------------------------
if(EXISTS "${PROJECT_SOURCE_DIR}/ui/CMakeLists.txt")
    add_subdirectory(ui)
    target_compile_definitions(lib-ui PUBLIC LV_LVGL_H_INCLUDE_SIMPLE)
    target_include_directories(lib-ui PUBLIC
        ${PROJECT_SOURCE_DIR}/ui
        ${PROJECT_SOURCE_DIR}/lvgl
    )
    list(APPEND APP_LIBS lib-ui)
    message(STATUS "LVGL Pro UI found in ui/")
else()
    message(STATUS "No LVGL Pro UI in ui/ yet: building without it")
endif()

add_executable(main ${APP_SOURCES})
target_include_directories(main PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_compile_definitions(main PRIVATE LV_CONF_INCLUDE_SIMPLE)
target_link_libraries(main ${APP_LIBS})

# Strict warnings for YOUR code in Debug builds: they catch many beginner mistakes
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(main PRIVATE -Wall -Wextra -Wshadow -Wno-unused-parameter)
endif()

# "cmake --build build --target run" builds and starts the simulator
add_custom_target(run
    COMMAND $<TARGET_FILE:main>
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    DEPENDS main
    VERBATIM
)
