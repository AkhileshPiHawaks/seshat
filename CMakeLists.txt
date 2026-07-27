cmake_minimum_required(VERSION 3.21)
project(seshat LANGUAGES CXX)

# Suppress FindBoost CMP0167 policy warning for newer CMake versions
if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    symfeatures.cc featureson.cc online.cc
    sample.cc stroke.cc
    seshat.cc meparser.cc gparser.cc grammar.cc production.cc symrec.cc
    duration.cc segmentation.cc sparel.cc gmm.cc
    tablecyk.cc cellcyk.cc hypothesis.cc logspace.cc
    rnnlib4seshat/Random.cpp rnnlib4seshat/DataExporter.cpp
    rnnlib4seshat/WeightContainer.cpp rnnlib4seshat/ClassificationLayer.cpp
    rnnlib4seshat/Layer.cpp rnnlib4seshat/Mdrnn.cpp
    rnnlib4seshat/Optimiser.cpp
    getopt.cpp
)

# Find Dependencies
find_package(XercesC REQUIRED)
find_package(Boost REQUIRED COMPONENTS unit_test_framework)

# ============================================================================
# TARGET 1: Static Library (seshat_static -> seshat.lib)
# ============================================================================
add_library(seshat_static STATIC ${SOURCES})
set_target_properties(seshat_static PROPERTIES OUTPUT_NAME "seshat")

target_include_directories(seshat_static PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/rnnlib4seshat
)

target_link_libraries(seshat_static PRIVATE 
    XercesC::XercesC
    Boost::unit_test_framework
)

# ============================================================================
# TARGET 2: Dynamic Library (seshat_shared -> seshat.dll & seshat.lib import)
# ============================================================================
add_library(seshat_shared SHARED ${SOURCES})
set_target_properties(seshat_shared PROPERTIES OUTPUT_NAME "seshat")

# Instruct MSVC to automatically scan and export all symbols to the DLL 
# without requiring manual __declspec(dllexport) tags in the header files
set_target_properties(seshat_shared PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

target_include_directories(seshat_shared PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/rnnlib4seshat
)

target_link_libraries(seshat_shared PRIVATE 
    XercesC::XercesC
    Boost::unit_test_framework
)

# ============================================================================
# Global Compile Options, Definitions, and Policies
# ============================================================================
add_compile_definitions(_HAS_STD_BYTE=0)

if (MSVC)
    # Apply settings to both targets
    target_compile_options(seshat_static PRIVATE /W3)
    target_compile_options(seshat_shared PRIVATE /W3)
    
    target_compile_options(seshat_static PUBLIC $<$<CONFIG:Debug>:/Od> $<$<CONFIG:Release>:/O2>)
    target_compile_options(seshat_shared PUBLIC $<$<CONFIG:Debug>:/Od> $<$<CONFIG:Release>:/O2>)
    
    target_compile_definitions(seshat_static PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS BOOST_TIMER_ENABLE_DEPRECATED NO_STD_BYTE)
    target_compile_definitions(seshat_shared PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS BOOST_TIMER_ENABLE_DEPRECATED NO_STD_BYTE)
else()
    target_compile_options(seshat_static PRIVATE -O3 -Wno-unused-result)
    target_compile_options(seshat_shared PRIVATE -O3 -Wno-unused-result)
    
    target_compile_definitions(seshat_static PRIVATE BOOST_TIMER_ENABLE_DEPRECATED)
    target_compile_definitions(seshat_shared PRIVATE BOOST_TIMER_ENABLE_DEPRECATED)
endif()
