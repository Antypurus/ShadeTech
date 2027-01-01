file(GLOB_RECURSE SHD_TEST_SOURCES CONFIGURE_DEPENDS
    *.cpp
    *.h)

# gtest needs the c++ standard library, so only the test files are compiled with it
add_executable(ShadeTech-tests EXCLUDE_FROM_ALL ${SHD_TEST_SOURCES})
target_link_libraries(ShadeTech-tests PRIVATE shd_core GTest::gtest_main)
if(NOT WIN32)
    # match the engine, otherwise tests deriving from its polymorphic classes fail to link (missing typeinfo).
    # not on windows, where the msvc stl has no std::any without rtti and gtest's headers need it
    target_compile_options(ShadeTech-tests PRIVATE -fno-rtti)
endif()
add_test(NAME ShadeTech-tests COMMAND ShadeTech-tests)
