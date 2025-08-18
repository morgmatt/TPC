# ===================================
# 🚂 Analysis Tasks Library
# ===================================

# This directory contains analysis task implementations

# Header-only library for tasks
add_library(TPCTasks INTERFACE)

# Dependencies
target_link_libraries(TPCTasks INTERFACE
    TPC::Core
    TPC::Tables
)

# Include directory
target_include_directories(TPCTasks INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Headers (for IDE and documentation)
set(TASK_HEADERS
    DriftVelocityTask.hh
    HitFinderTask.hh
    # TODO: Add future tasks
    # ClusteringTask.hh
    # TrackFindingTask.hh
    # DLCAnalysisTask.hh
    # LaserAnalysisTask.hh
)

# Make headers visible to IDEs
target_sources(TPCTasks INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/DriftVelocityTask.hh>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/HitFinderTask.hh>
)

# Alias for easier usage
add_library(TPC::Tasks ALIAS TPCTasks)

message(STATUS "🚂 Tasks library configured (header-only)")
