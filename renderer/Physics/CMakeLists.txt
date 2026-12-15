cmake_minimum_required(VERSION 3.22)
project(AstraforaCloth LANGUAGES CXX)
if(NOT EXISTS "${JOLT_PATH}/Build/CMakeLists.txt")
    message(FATAL_ERROR "Supply the extracted Jolt Physics tree")
endif()
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
foreach(feature GENERATE_DEBUG_SYMBOLS INTERPROCEDURAL_OPTIMIZATION ENABLE_ALL_WARNINGS
        DEBUG_RENDERER_IN_DEBUG_AND_RELEASE PROFILER_IN_DEBUG_AND_RELEASE ENABLE_INSTALL
        JPH_USE_DX12 JPH_USE_VK JPH_USE_MTL JPH_USE_CPU_COMPUTE ENABLE_OBJECT_STREAM
        USE_AVX USE_AVX2 USE_SSE4_1 USE_SSE4_2 USE_F16C USE_FMADD USE_LZCNT USE_TZCNT)
    set(${feature} OFF CACHE BOOL "" FORCE)
endforeach()
add_subdirectory("${JOLT_PATH}/Build" library EXCLUDE_FROM_ALL)
add_library(AstraWind STATIC Wind.cpp)
target_compile_features(AstraWind PRIVATE cxx_std_17)
target_link_libraries(AstraWind PRIVATE Jolt)
target_compile_options(AstraWind PRIVATE /utf-8 /EHsc)
