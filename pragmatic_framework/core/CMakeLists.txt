# ===================================
# 🛠️ Core Framework Library
# ===================================

# This directory contains core framework components

# Header-only library for core components
add_library(TPCCore INTERFACE)

# Dependencies
target_link_libraries(TPCCore INTERFACE
    TPC::Tables
    ${ROOT_LIBRARIES}
)

# Include directories
target_include_directories(TPCCore INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${ROOT_INCLUDE_DIRS}
)

# Compiler features
target_compile_features(TPCCore INTERFACE cxx_std_11)

# Headers (for IDE and documentation)
set(CORE_HEADERS
    TPCTask.hh
    DataManager.hh
    Workflow.hh
)

# Make headers visible to IDEs
target_sources(TPCCore INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/TPCTask.hh>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/DataManager.hh>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Workflow.hh>
)

# Alias for easier usage
add_library(TPC::Core ALIAS TPCCore)

message(STATUS "🛠️ Core library configured (header-only)")
