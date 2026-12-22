cmake_minimum_required(VERSION 3.20)
project(MaonoVoiceStudio LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(maono_dsp STATIC src/maono_dsp.cpp)
target_include_directories(maono_dsp PUBLIC src)
set_target_properties(maono_dsp PROPERTIES POSITION_INDEPENDENT_CODE ON)

# VST2-compatible effect module for 64-bit Windows hosts (including Equalizer APO).
add_library(MAONOVoiceStudio MODULE src/vst2_wrapper.cpp)
target_include_directories(MAONOVoiceStudio PRIVATE src)
target_link_libraries(MAONOVoiceStudio PRIVATE maono_dsp)
set_target_properties(MAONOVoiceStudio PROPERTIES PREFIX "" SUFFIX ".dll")

add_executable(maono_dsp_test src/test_main.cpp)
target_link_libraries(maono_dsp_test PRIVATE maono_dsp)

if(MSVC)
  target_compile_options(maono_dsp PRIVATE /O2 /W4)
  target_compile_options(MAONOVoiceStudio PRIVATE /O2 /W4)
  target_compile_options(maono_dsp_test PRIVATE /O2 /W4)
else()
  target_compile_options(maono_dsp PRIVATE -O3 -Wall -Wextra -Wpedantic)
  target_compile_options(MAONOVoiceStudio PRIVATE -O3 -Wall -Wextra -Wpedantic)
endif()
