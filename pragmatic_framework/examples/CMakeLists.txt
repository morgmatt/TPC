# ===================================
# 📝 Examples and Tests
# ===================================

# This directory contains examples and test programs

# ===================================
# 🎯 EXAMPLE EXECUTABLES
# ===================================

# Test workflow base
add_executable(test_workflow test_workflow.cxx)
target_link_libraries(test_workflow
    TPC::Core
    TPC::Tables
    TPC::Tasks
    ${ROOT_LIBRARIES}
)

# Test multi-task pipeline
add_executable(test_multi_task test_multi_task.cxx)
target_link_libraries(test_multi_task
    TPC::Core
    TPC::Tables
    TPC::Tasks
    ${ROOT_LIBRARIES}
)

# Test complete framework
add_executable(test_framework test_framework_main.cxx)
target_link_libraries(test_framework
    TPC::Core
    TPC::Tables
    TPC::Tasks
    ${ROOT_LIBRARIES}
)

# ===================================
# 🧪 TESTING
# ===================================

# Add tests to CTest
add_test(NAME WorkflowBasicTest COMMAND test_workflow)
add_test(NAME WorkflowMultiTaskTest COMMAND test_multi_task)
add_test(NAME FrameworkCompleteTest COMMAND test_framework)

# Set test properties
set_tests_properties(WorkflowBasicTest PROPERTIES
    TIMEOUT 30
    PASS_REGULAR_EXPRESSION "TEST COMPLETATO"
)

set_tests_properties(WorkflowMultiTaskTest PROPERTIES
    TIMEOUT 30
    PASS_REGULAR_EXPRESSION "PIPELINE COMPLETATA"
)

set_tests_properties(FrameworkCompleteTest PROPERTIES
    TIMEOUT 30
    PASS_REGULAR_EXPRESSION "FRAMEWORK TEST COMPLETATO"
)

# ===================================
# 📋 EXAMPLE PROPERTIES
# ===================================

# Set target properties
set_target_properties(test_workflow test_multi_task test_framework
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

message(STATUS "📝 Examples configured: test_workflow, test_multi_task, test_framework")
