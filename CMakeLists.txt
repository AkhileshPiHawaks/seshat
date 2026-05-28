cmake_minimum_required(VERSION 3.15)
project(seshat VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build type defaults
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Platform-specific settings
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror=unused-result)
endif()

# Optimization flags
if(CMAKE_BUILD_TYPE MATCHES Release)
    if(MSVC)
        add_compile_options(/O2)
    else()
        add_compile_options(-O3)
    endif()
endif()

# Find required packages
find_package(XercesC REQUIRED)

# Optional: Find Boost (headers only)
find_package(Boost 1.70 QUIET)

# Source files
set(SESHAT_SOURCES
    # Main
    seshat.cc
    
    # Features
    symfeatures.cc
    featureson.cc
    online.cc
    
    # Sample/Stroke
    sample.cc
    stroke.cc
    
    # Parser
    meparser.cc
    gparser.cc
    grammar.cc
    production.cc
    symrec.cc
    duration.cc
    segmentation.cc
    sparel.cc
    gmm.cc
    
    # CYK Table
    tablecyk.cc
    cellcyk.cc
    hypothesis.cc
    logspace.cc
    
    # RNNLIB
    rnnlib4seshat/Random.cpp
    rnnlib4seshat/DataExporter.cpp
    rnnlib4seshat/WeightContainer.cpp
    rnnlib4seshat/ClassificationLayer.cpp
    rnnlib4seshat/Layer.cpp
    rnnlib4seshat/Mdrnn.cpp
    rnnlib4seshat/Optimiser.cpp
)

# Create executable
add_executable(seshat ${SESHAT_SOURCES})

# Include directories
target_include_directories(seshat PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/rnnlib4seshat
)

# Link libraries
target_link_libraries(seshat PRIVATE
    XercesC::XercesC
    m
)

if(Boost_FOUND)
    target_include_directories(seshat PRIVATE ${Boost_INCLUDE_DIRS})
endif()

# Compiler features
target_compile_features(seshat PRIVATE cxx_std_17)

# Installation
install(TARGETS seshat DESTINATION bin)
install(FILES README.md DESTINATION share/doc/seshat)
install(DIRECTORY Config DESTINATION share/seshat)
install(DIRECTORY SampleMathExps DESTINATION share/seshat)
