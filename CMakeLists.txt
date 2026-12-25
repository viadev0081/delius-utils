cmake_minimum_required(VERSION 3.16)

project(delius-utils
    VERSION 1.0.0
    LANGUAGES CXX C Fortran
)

# For C
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# For C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# For FORTRAN 95
set(CMAKE_Fortran_FLAGS "${CMAKE_Fortran_FLAGS} -std=gnu")

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# --- ncursesw ---------------------------------------------------------------
set(CURSES_NEED_NCURSES TRUE)
set(CURSES_NEED_WIDE TRUE)
find_package(Curses REQUIRED)

# --- change-script ----------------------------------------------------------
add_executable(cs
    change-script/src/main.cpp
    change-script/src/lib/utf8-helpers.cpp
    change-script/src/lib/lib.cpp
)

target_include_directories(cs PRIVATE
    change-script/src
    change-script/src/lib/
    ${CURSES_INCLUDE_DIRS}
)

target_link_libraries(cs PRIVATE ${CURSES_LIBRARIES})

set_target_properties(cs PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/change-script/bin"
)

# --- cash-terminal ----------------------------------------------------------
add_executable(ct
    cash-terminal/src/main.cpp
    cash-terminal/src/lib/lib.cpp
    cash-terminal/src/lib/utf8-helpers.cpp
    cash-terminal/src/lib/money-and-time-helpers.cpp
    cash-terminal/src/lib/storage-and-catalog.cpp
)

target_include_directories(ct PRIVATE
    cash-terminal/src
    cash-terminal/src/lib
    ${CURSES_INCLUDE_DIRS}
)

target_link_libraries(ct PRIVATE ${CURSES_LIBRARIES})

set_target_properties(ct PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/cash-terminal/bin"
)

# Ship the runtime data next to the built binary.
add_custom_command(TARGET ct POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/cash-terminal/data"
        "$<TARGET_FILE_DIR:ct>/data"
    COMMENT "Copying cash-terminal data"
)

# --- fastfetch-logos --------------------------------------------------------
add_executable(ffl
    fastfetch-logos/src/main.cpp
)

target_include_directories(ffl PRIVATE fastfetch-logos/src)
target_link_libraries(ffl PRIVATE ${CURSES_LIBRARIES})
target_include_directories(ffl PRIVATE ${CURSES_INCLUDE_DIRS})

set_target_properties(ffl PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/fastfetch-logos/bin"
)


# --- timer ---------------------------------------------------------------
add_executable(timer
    timer/src/main.cpp
    timer/src/lib/lib.cpp
)

target_include_directories(timer PRIVATE timer/src)
target_link_libraries(timer PRIVATE ${CURSES_LIBRARIES})
target_include_directories(timer PRIVATE ${CURSES_INCLUDE_DIRS})

set_target_properties(timer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/timer/bin"
)

# --- arglog -------------------------------------------------------------
add_executable(arglog
    arglog/src/main.c
)

target_include_directories(arglog PRIVATE arglog/src)

set_target_properties(arglog PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/arglog/bin"
)

# --- fcmd ----------------------------------------------------------------
add_executable(fcmd
    fortran/cmd.f95
)

target_compile_options(fcmd PRIVATE -std=gnu)

set_target_properties(fcmd PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/fcmd/bin"
    Fortran_MODULE_DIRECTORY "${CMAKE_BINARY_DIR}/fcmd/bin"
)
