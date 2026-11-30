add_library(automixer_dsp INTERFACE)
add_library(automixer::dsp ALIAS automixer_dsp)

target_include_directories(automixer_dsp INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_compile_features(automixer_dsp INTERFACE cxx_std_20)
