# Headless DSP unit tests.

include(FetchContent)
FetchContent_Declare(catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.7.1
)
FetchContent_MakeAvailable(catch2)

add_executable(automixer_dsp_tests
    test_unity_gain.cpp
    test_nan_inf_stability.cpp
    test_state_transitions.cpp
    test_gain_sharing.cpp
    test_nom.cpp
)

target_link_libraries(automixer_dsp_tests PRIVATE
    automixer::dsp
    Catch2::Catch2WithMain
)

target_compile_features(automixer_dsp_tests PRIVATE cxx_std_20)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(automixer_dsp_tests)

# Functional tests: run the built automixer-cli binary end to end on
# generated WAV fixtures and assert on the processed output.
add_executable(automixer_functional_tests
    test_functional_cli.cpp
)
target_include_directories(automixer_functional_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/cli)
target_link_libraries(automixer_functional_tests PRIVATE
    automixer::dsp
    Catch2::Catch2 # own main() to resolve the CLI path from argv[0]
)
target_compile_features(automixer_functional_tests PRIVATE cxx_std_20)
add_dependencies(automixer_functional_tests automixer-cli)
add_custom_command(TARGET automixer_functional_tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:automixer-cli> $<TARGET_FILE_DIR:automixer_functional_tests>
)
catch_discover_tests(automixer_functional_tests)
