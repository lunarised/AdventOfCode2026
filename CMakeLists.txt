cmake_minimum_required(VERSION 3.21)
project(advent_of_code_2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Every src/days/dayNN.cpp supplies solve1 and solve2. Other solve1*/solve2*
# definitions with the same signature are discovered and run as variants.
file(GLOB DAY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/days/day??.cpp")
file(GLOB SAMPLE_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/examples/day??.txt")
list(SORT DAY_SOURCES)
if(NOT DAY_SOURCES)
  message(FATAL_ERROR "Add at least one src/days/dayNN.cpp solution")
endif()

set(REGISTRY "#include \"aoc.hpp\"\n#include <utility>\n\n")
set(MANIFEST "{\n  \"totalDays\": 12,\n  \"days\": [\n")
set(DAY_NAMES "")
set(FIRST_DAY TRUE)
foreach(DAY_SOURCE IN LISTS DAY_SOURCES)
  get_filename_component(DAY_NAME "${DAY_SOURCE}" NAME_WE)
  if(NOT DAY_NAME MATCHES "^day(0[0-9]|1[0-2])$")
    message(FATAL_ERROR "Expected day00 through day12, got ${DAY_NAME}")
  endif()
  # Reconfigure when a function is added to an existing day file.
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${DAY_SOURCE}")
  file(READ "${DAY_SOURCE}" DAY_CONTENT)
  string(REGEX MATCHALL "std::string[ \t\r\n]+solve[12][A-Za-z0-9_]*[ \t\r\n]*\\([^)]*\\)[ \t\r\n]*\\{" SOLVE_DEFINITIONS "${DAY_CONTENT}")
  set(DAY_SOLVES "")
  foreach(SOLVE_DEFINITION IN LISTS SOLVE_DEFINITIONS)
    string(REGEX MATCH "solve[12][A-Za-z0-9_]*" SOLVE_NAME "${SOLVE_DEFINITION}")
    list(APPEND DAY_SOLVES "${SOLVE_NAME}")
  endforeach()
  list(REMOVE_DUPLICATES DAY_SOLVES)
  foreach(REQUIRED_SOLVE solve1 solve2)
    if(NOT REQUIRED_SOLVE IN_LIST DAY_SOLVES)
      message(FATAL_ERROR "${DAY_NAME} must define ${REQUIRED_SOLVE}(const aoc::Input&)")
    endif()
  endforeach()
  list(REMOVE_ITEM DAY_SOLVES solve1 solve2)
  set("DAY_VARIANTS_${DAY_NAME}" "${DAY_SOLVES}")
  string(APPEND REGISTRY "namespace ${DAY_NAME} { std::string solve1(const aoc::Input&); std::string solve2(const aoc::Input&); ")
  foreach(SOLVE_NAME IN LISTS DAY_SOLVES)
    string(APPEND REGISTRY "std::string ${SOLVE_NAME}(const aoc::Input&); ")
  endforeach()
  string(APPEND REGISTRY "}\n")
  if(NOT FIRST_DAY)
    string(APPEND MANIFEST ",\n")
    string(APPEND DAY_NAMES " ")
  endif()
  set(FIRST_DAY FALSE)
  string(APPEND DAY_NAMES "${DAY_NAME}")
  string(APPEND MANIFEST "    {\"id\": \"${DAY_NAME}\", \"source\": \"source/${DAY_NAME}.cpp\"")
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/examples/${DAY_NAME}.txt")
    string(APPEND MANIFEST ", \"sample\": \"examples/${DAY_NAME}.txt\"")
  endif()
  string(APPEND MANIFEST "}")
endforeach()
string(APPEND MANIFEST "\n  ]\n}\n")
string(APPEND REGISTRY "\nnamespace aoc {\n")
string(APPEND REGISTRY "Result run_parts(Solve solve1, Solve solve2, const Input& input) {\n")
string(APPEND REGISTRY "  auto part1 = time_solve(solve1, input);\n  auto part2 = time_solve(solve2, input);\n")
string(APPEND REGISTRY "  return {std::move(part1.answer), std::move(part2.answer),\n")
string(APPEND REGISTRY "          part1.ms, part2.ms, part1.runs, part2.runs, {}};\n}\n")
string(APPEND REGISTRY "void run_variant(Result& result, int part, std::string_view name, Solve solve, const Input& input) {\n")
string(APPEND REGISTRY "  auto answer = time_solve(solve, input);\n")
string(APPEND REGISTRY "  result.variants.push_back({part, std::string(name), std::move(answer.answer),\n")
string(APPEND REGISTRY "      answer.ms, answer.runs});\n}\n")
string(APPEND REGISTRY "bool solve_day(std::string_view day, const Input& input, Result& result) {\n")
foreach(DAY_SOURCE IN LISTS DAY_SOURCES)
  get_filename_component(DAY_NAME "${DAY_SOURCE}" NAME_WE)
  string(APPEND REGISTRY "  if (day == \"${DAY_NAME}\") {\n    result = run_parts(${DAY_NAME}::solve1, ${DAY_NAME}::solve2, input);\n")
  foreach(SOLVE_NAME IN LISTS DAY_VARIANTS_${DAY_NAME})
    if(SOLVE_NAME MATCHES "^solve1")
      set(PART 1)
    else()
      set(PART 2)
    endif()
    string(APPEND REGISTRY "    run_variant(result, ${PART}, \"${SOLVE_NAME}\", ${DAY_NAME}::${SOLVE_NAME}, input);\n")
  endforeach()
  string(APPEND REGISTRY "    return true;\n  }\n")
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
  set(SAMPLE_COPIES "")
  foreach(SAMPLE_FILE IN LISTS SAMPLE_FILES)
    get_filename_component(SAMPLE_NAME "${SAMPLE_FILE}" NAME)
    list(APPEND SAMPLE_COPIES
      COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${SAMPLE_FILE}" "${STATIC_DIR}/examples/${SAMPLE_NAME}")
  endforeach()
  add_custom_target(hugo_package ALL
    COMMAND "${CMAKE_COMMAND}" -E rm -rf "${STATIC_DIR}/source" "${STATIC_DIR}/examples"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${STATIC_DIR}/source" "${STATIC_DIR}/examples" "${HUGO_DIR}/layouts/aoc" "${HUGO_DIR}/content/aoc"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/hugo/layouts/aoc/list.html" "${HUGO_DIR}/layouts/aoc/list.html"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/hugo/content/aoc/_index.md" "${HUGO_DIR}/content/aoc/_index.md"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/web/app.js" "${STATIC_DIR}/app.js"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/web/highlight.js" "${STATIC_DIR}/highlight.js"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/web/worker.js" "${STATIC_DIR}/worker.js"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/web/style.css" "${STATIC_DIR}/style.css"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_BINARY_DIR}/days.json" "${STATIC_DIR}/days.json"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:aoc2026>" "${STATIC_DIR}/aoc2026.js"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE_DIR:aoc2026>/aoc2026.wasm" "${STATIC_DIR}/aoc2026.wasm"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/src/aoc.hpp" "${STATIC_DIR}/source/aoc.hpp"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/src/runner.cpp" "${STATIC_DIR}/source/runner.cpp"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/CMakeLists.txt" "${STATIC_DIR}/source/CMakeLists.txt"
    ${SOURCE_COPIES}
    ${SAMPLE_COPIES}
    DEPENDS aoc2026
    COMMENT "Preparing the Hugo package in ${HUGO_DIR}"
  )
endif()
