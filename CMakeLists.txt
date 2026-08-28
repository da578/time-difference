cmake_minimum_required(VERSION 3.20)
project(time_difference C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Enable compiler documentation checks and strict warnings
if (CMAKE_C_COMPILER_ID MATCHES "Clang")
  add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Wdocumentation
    -Wdocumentation-unknown-command
    -Werror=documentation
  )
elseif (CMAKE_C_COMPILER_ID MATCHES "GNU")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Static library target
add_library(time_difference_lib STATIC
  src/time_difference.c
)
target_include_directories(time_difference_lib PUBLIC include)

# Binary executable target
add_executable(time_difference
  src/main.c
)
target_link_libraries(time_difference PRIVATE time_difference_lib)

# Ensure console subsystem compatibility on Windows/MinGW
if (WIN32 AND CMAKE_C_COMPILER_ID MATCHES "GNU")
  target_link_options(time_difference PRIVATE -mconsole)
endif()

# Automated Doxygen documentation build target
option(ENABLE_DOCS "Build documentation using Doxygen" ON)
if (ENABLE_DOCS)
  find_package(Doxygen)
  if (DOXYGEN_FOUND)
    set(DOXYGEN_IN ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile)

    add_custom_target(docs
      COMMAND ${DOXYGEN_EXECUTABLE} ${DOXYGEN_IN}
      WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
      COMMENT "Generating API documentation with Doxygen (strict mode)..."
      VERBATIM
    )
  endif()
endif()
