include(CTest)

include("cmake/configure_input_paths.cmake")

add_subdirectory(Catch2 SYSTEM)

setup_std_lib(Catch2)
setup_sanitizers(Catch2)

if(ENABLE_FUZZ_TESTS)

  function(setup_std_lib_for_targets DIR)
    get_property(
      TGTS
      DIRECTORY "${DIR}"
      PROPERTY BUILDSYSTEM_TARGETS)
    foreach(TGT IN LISTS TGTS)
      setup_std_lib(${TGT})
    endforeach()
    get_property(
      SUBDIRS
      DIRECTORY "${DIR}"
      PROPERTY SUBDIRECTORIES)
    foreach(SUBDIR IN LISTS SUBDIRS)
      setup_std_lib_for_targets("${SUBDIR}")
    endforeach()
  endfunction()

  add_subdirectory(fuzztest SYSTEM)
  setup_std_lib_for_targets(fuzztest)
endif()

list(APPEND EXCLUDED_TESTS aoc22_day16)

function(configure_tests YEAR)
  configure_test_inputs(${YEAR})

  file(GLOB SOURCE_FILES aoc${YEAR}/*.cpp)
  foreach(SRC IN LISTS SOURCE_FILES)
    get_filename_component(FILENAME ${SRC} NAME_WE)
    set(TEST_NAME aoc${YEAR}_${FILENAME})
    add_executable(${TEST_NAME})

    setup_compiler_warnings(${TEST_NAME})
    setup_sanitizers(${TEST_NAME})
    setup_std_lib(${TEST_NAME})
    setup_clang_tidy(${TEST_NAME})
    setup_msvc_analysis(${TEST_NAME})
    setup_tests_flags(${TEST_NAME})
    setup_coverage_report_flags(${TEST_NAME})

    target_sources(
      ${TEST_NAME}
      PRIVATE main.cpp
      PRIVATE ${SRC})

    target_include_directories(
      ${TEST_NAME}
      PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
      PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/aoc${YEAR}
      PRIVATE ${CMAKE_SOURCE_DIR}/include/aoc${YEAR})

    target_link_libraries(
      ${TEST_NAME}
      PRIVATE Catch2
      PRIVATE aoc)

    if(ENABLE_FUZZ_TESTS)
      link_fuzztest(${TEST_NAME})
    endif()

    list(FIND EXCLUDED_TESTS ${TEST_NAME} index)
    if(${index} EQUAL -1)
      add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
      setup_coverate_report_env(${TEST_NAME})
    endif()
  endforeach()
endfunction()

# The common modules are private to the aoc library, so their tests compile them
# directly.
function(configure_common_tests)
  set(COMMON ${CMAKE_SOURCE_DIR}/src/common)
  file(GLOB SOURCE_FILES common/*.cpp)
  file(GLOB MODULE_FILES ${COMMON}/*.cppm)
  set(TEST_NAME common_tests)
  add_executable(${TEST_NAME})

  setup_compiler_warnings(${TEST_NAME})
  setup_sanitizers(${TEST_NAME})
  setup_std_lib(${TEST_NAME})
  setup_clang_tidy(${TEST_NAME})
  setup_msvc_analysis(${TEST_NAME})
  setup_tests_flags(${TEST_NAME})
  setup_coverage_report_flags(${TEST_NAME})

  target_sources(
    ${TEST_NAME}
    PRIVATE main.cpp
    PRIVATE ${SOURCE_FILES}
    PRIVATE FILE_SET
            private_modules
            TYPE
            CXX_MODULES
            BASE_DIRS
            ${COMMON}
            FILES
            ${MODULE_FILES})

  target_link_libraries(${TEST_NAME} PRIVATE Catch2)

  if(ENABLE_FUZZ_TESTS)
    link_fuzztest(${TEST_NAME})
  endif()

  add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
  setup_coverate_report_env(${TEST_NAME})
endfunction()

configure_common_tests()
configure_tests(22)
configure_tests(23)
configure_tests(24)
configure_tests(25)
configure_tests(26)
