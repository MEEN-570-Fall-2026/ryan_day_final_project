file(GLOB_RECURSE SOLVER_TESTS_SOURCES
    CONFIGURE_DEPENDS
    LIST_DIRECTORIES false
    "${CMAKE_CURRENT_SOURCE_DIR}/SolverTests/*.cpp"
)
include(GoogleTest)

add_executable(
    tests
    Modeler_unittests.cpp
    Parser_unittests.cpp
    Interpreter_unittests.cpp
    Mesher_unittests.cpp
    ${SOLVER_TESTS_SOURCES}
)
target_sources(tests
    PRIVATE
        Modeler_unittests.cpp
        Parser_unittests.cpp
        Interpreter_unittests.cpp
        Mesher_unittests.cpp
        ${SOLVER_TESTS_SOURCES}
)
target_compile_features(tests PRIVATE cxx_std_20)
target_include_directories(tests
    PRIVATE
        "${GTEST_INCLUDE_DIRS}"
        Modeler
        Parser
        Interpreter
        Mesher
        Solvers
)
target_link_libraries(tests
    GTest::gtest_main
    Modeler
    Parser
    Interpreter
    Mesher
    Solvers
)

target_compile_definitions(tests PRIVATE
    TEST_FILES_DIR="${CMAKE_CURRENT_BINARY_DIR}/test_files"
)

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/test_files"
     DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")

gtest_discover_tests(tests)

