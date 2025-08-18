# ===================================
# 📊 Tables Library
# ===================================

# This directory contains data tables (SOA design)

# Header-only library for tables
add_library(TPCTables INTERFACE)

# Include directory
target_include_directories(TPCTables INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Headers (for IDE and documentation)
set(TABLE_HEADERS
    HitsTable.hh
    # TODO: Add future tables
    # ClustersTable.hh
    # TracksTable.hh
    # EventsTable.hh
)

# Make headers visible to IDEs
target_sources(TPCTables INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/HitsTable.hh>
)

# Alias for easier usage
add_library(TPC::Tables ALIAS TPCTables)

message(STATUS "📊 Tables library configured (header-only)")
