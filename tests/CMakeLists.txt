add_executable(compiler_tests 
    test_lexer.cpp
    test_parser.cpp 
    test_transformer.cpp
    test_generator.cpp
    test_lisp_interpreter.cpp
)

target_link_libraries(compiler_tests
    PRIVATE
    gtest_main
    compiler_lib
)

include(GoogleTest)
gtest_discover_tests(compiler_tests)
