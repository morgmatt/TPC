# ===================================
# 🛠️ Utilities Library (Future)
# ===================================

# This directory is reserved for future utilities

# For now, create an empty interface library
add_library(TPCUtils INTERFACE)

# Alias for consistency
add_library(TPC::Utils ALIAS TPCUtils)

message(STATUS "🛠️ Utils library configured (empty for now)")
