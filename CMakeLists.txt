cmake_minimum_required(VERSION 3.20)
project(MaonoVoiceStudioCore LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(maono_dsp STATIC
    src/maono_dsp.cpp
)
target_include_directories(maono_dsp PUBLIC src)

add_executable(maono_dsp_test src/test_main.cpp)
target_link_libraries(maono_dsp_test PRIVATE maono_dsp)
if(MSVC)
  target_compile_options(maono_dsp PRIVATE /O2 /W4)
  target_compile_options(maono_dsp_test PRIVATE /O2 /W4)
else()
  target_compile_options(maono_dsp PRIVATE -O3 -Wall -Wextra -Wpedantic)
endif()
