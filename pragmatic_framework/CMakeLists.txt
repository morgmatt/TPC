# ===================================
# 🚂 TPC Pragmatic Framework
# ===================================

cmake_minimum_required(VERSION 3.12)
project(TPCFramework VERSION 1.0.0 LANGUAGES CXX)

# ===================================
# 🎯 PROJECT SETTINGS
# ===================================

# C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -Wall")

# ===================================
# 🔧 EXTERNAL DEPENDENCIES
# ===================================

# Find ROOT
find_package(ROOT REQUIRED COMPONENTS Core RIO Net Hist Graf Graf3d Gpad Tree TreePlayer)

# Include ROOT
include(${ROOT_USE_FILE})

# ===================================
# 📁 PROJECT STRUCTURE
# ===================================

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/tables
    ${CMAKE_CURRENT_SOURCE_DIR}/tasks
    ${CMAKE_CURRENT_SOURCE_DIR}/utils
)

# ===================================
# 🧪 TESTING
# ===================================

# Enable testing
enable_testing()

# ===================================
# 🏗️ SUBDIRECTORIES
# ===================================

# Add subdirectories (in dependency order)
add_subdirectory(tables)
add_subdirectory(core)
add_subdirectory(tasks)
add_subdirectory(examples)

# Add utils if needed in future
# add_subdirectory(utils)

# ===================================
# 📋 PROJECT INFO
# ===================================

message(STATUS "🚂 TPC Pragmatic Framework ${PROJECT_VERSION}")
message(STATUS "📁 Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "🔧 C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "🎯 ROOT found: ${ROOT_VERSION}")

# ===================================
# 📦 INSTALLATION (Future)
# ===================================

# TODO: Add installation rules
# install(TARGETS ... DESTINATION ...)
# install(FILES TPCFramework.hh DESTINATION include)
