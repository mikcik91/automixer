# Headless DSP unit tests.

include(FetchContent)
FetchContent_Declare(catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.7.1
)
FetchContent_MakeAvailable(catch2)

add_executable(automixer_dsp_tests
    test_smoke.cpp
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
