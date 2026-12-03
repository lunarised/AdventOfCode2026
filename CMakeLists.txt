cmake_minimum_required(VERSION 3.21)
project(advent_of_code_2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Every src/days/dayNN.cpp supplies dayNN::solve(std::string_view).
file(GLOB DAY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/days/day??.cpp")
list(SORT DAY_SOURCES)
if(NOT DAY_SOURCES)
  message(FATAL_ERROR "Add at least one src/days/dayNN.cpp solution")
endif()

set(REGISTRY "#include \"aoc.hpp\"\n\n")
set(MANIFEST "{\n  \"totalDays\": 12,\n  \"days\": [\n")
set(DAY_NAMES "")
set(FIRST_DAY TRUE)
foreach(DAY_SOURCE IN LISTS DAY_SOURCES)
  get_filename_component(DAY_NAME "${DAY_SOURCE}" NAME_WE)
  if(NOT DAY_NAME MATCHES "^day(0[0-9]|1[0-2])$")
    message(FATAL_ERROR "Expected day00 through day12, got ${DAY_NAME}")
  endif()
  string(APPEND REGISTRY "namespace ${DAY_NAME} { aoc::Result solve(std::string_view); }\n")
  if(NOT FIRST_DAY)
    string(APPEND MANIFEST ",\n")
    string(APPEND DAY_NAMES " ")
  endif()
  set(FIRST_DAY FALSE)
  string(APPEND DAY_NAMES "${DAY_NAME}")
  string(APPEND MANIFEST "    {\"id\": \"${DAY_NAME}\", \"source\": \"source/${DAY_NAME}.cpp\"}")
endforeach()
string(APPEND MANIFEST "\n  ]\n}\n")
string(APPEND REGISTRY "\nnamespace aoc {\n")
string(APPEND REGISTRY "bool solve_day(std::string_view day, std::string_view input, Result& result) {\n")
foreach(DAY_SOURCE IN LISTS DAY_SOURCES)
  get_filename_component(DAY_NAME "${DAY_SOURCE}" NAME_WE)
  string(APPEND REGISTRY "  if (day == \"${DAY_NAME}\") { result = ${DAY_NAME}::solve(input); return true; }\n")
endforeach()
string(APPEND REGISTRY "  return false;\n}\n")
string(APPEND REGISTRY "std::string_view available_days() { return \"${DAY_NAMES}\"; }\n}\n")

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/registry.cpp" "${REGISTRY}")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/days.json" "${MANIFEST}")

add_executable(aoc2026 src/runner.cpp "${CMAKE_CURRENT_BINARY_DIR}/registry.cpp" ${DAY_SOURCES})
target_include_directories(aoc2026 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
if(MSVC)
  target_compile_options(aoc2026 PRIVATE /W4)
else()
  target_compile_options(aoc2026 PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(EMSCRIPTEN)
  set_target_properties(aoc2026 PROPERTIES SUFFIX ".js")
  target_compile_options(aoc2026 PRIVATE -fexceptions)
  target_link_options(aoc2026 PRIVATE
    -fexceptions
    -sMODULARIZE=1
    -sEXPORT_ES6=1
    -sEXPORT_NAME=createAoCRunner
    -sENVIRONMENT=web,worker
    -sEXPORTED_FUNCTIONS=_aoc_run
    -sEXPORTED_RUNTIME_METHODS=ccall
    -sALLOW_MEMORY_GROWTH=1
    -sFILESYSTEM=0
  )

  set(HUGO_DIR "${CMAKE_CURRENT_BINARY_DIR}/hugo")
  set(STATIC_DIR "${HUGO_DIR}/static/aoc")
  cmake_path(IS_PREFIX CMAKE_CURRENT_BINARY_DIR "${STATIC_DIR}/source" NORMALIZE SOURCE_IS_IN_BUILD)
  if(NOT SOURCE_IS_IN_BUILD)
    message(FATAL_ERROR "The generated source directory must stay inside the build directory")
  endif()
  set(SOURCE_COPIES "")
  foreach(DAY_SOURCE IN LISTS DAY_SOURCES)
    get_filename_component(DAY_FILE "${DAY_SOURCE}" NAME)
    list(APPEND SOURCE_COPIES
      COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${DAY_SOURCE}" "${STATIC_DIR}/source/${DAY_FILE}")
  endforeach()
  add_custom_target(hugo_package ALL
    COMMAND "${CMAKE_COMMAND}" -E rm -rf "${STATIC_DIR}/source"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${STATIC_DIR}/source" "${HUGO_DIR}/layouts/aoc" "${HUGO_DIR}/content/aoc"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/hugo/layouts/aoc/list.html" "${HUGO_DIR}/layouts/aoc/list.html"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/hugo/content/aoc/_index.md" "${HUGO_DIR}/content/aoc/_index.md"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/web/app.js" "${STATIC_DIR}/app.js"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/web/worker.js" "${STATIC_DIR}/worker.js"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/web/style.css" "${STATIC_DIR}/style.css"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_BINARY_DIR}/days.json" "${STATIC_DIR}/days.json"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:aoc2026>" "${STATIC_DIR}/aoc2026.js"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE_DIR:aoc2026>/aoc2026.wasm" "${STATIC_DIR}/aoc2026.wasm"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/src/aoc.hpp" "${STATIC_DIR}/source/aoc.hpp"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/src/runner.cpp" "${STATIC_DIR}/source/runner.cpp"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/CMakeLists.txt" "${STATIC_DIR}/source/CMakeLists.txt"
    ${SOURCE_COPIES}
    DEPENDS aoc2026
    COMMENT "Preparing the Hugo package in ${HUGO_DIR}"
  )
endif()
