# Headless offline WAV processor built on the pure DSP core.

add_executable(automixer-cli
    main.cpp
)
target_include_directories(automixer-cli PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(automixer-cli PRIVATE automixer::dsp)
target_compile_features(automixer-cli PRIVATE cxx_std_20)
