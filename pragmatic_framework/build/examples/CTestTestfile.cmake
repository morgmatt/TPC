# CMake generated Testfile for 
# Source directory: /home/matteo_morgante/TPC/pragmatic_framework/examples
# Build directory: /home/matteo_morgante/TPC/pragmatic_framework/build/examples
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(WorkflowBasicTest "/home/matteo_morgante/TPC/pragmatic_framework/build/bin/test_workflow")
set_tests_properties(WorkflowBasicTest PROPERTIES  PASS_REGULAR_EXPRESSION "TEST COMPLETATO" TIMEOUT "30" _BACKTRACE_TRIPLES "/home/matteo_morgante/TPC/pragmatic_framework/examples/CMakeLists.txt;43;add_test;/home/matteo_morgante/TPC/pragmatic_framework/examples/CMakeLists.txt;0;")
add_test(WorkflowMultiTaskTest "/home/matteo_morgante/TPC/pragmatic_framework/build/bin/test_multi_task")
set_tests_properties(WorkflowMultiTaskTest PROPERTIES  PASS_REGULAR_EXPRESSION "PIPELINE COMPLETATA" TIMEOUT "30" _BACKTRACE_TRIPLES "/home/matteo_morgante/TPC/pragmatic_framework/examples/CMakeLists.txt;44;add_test;/home/matteo_morgante/TPC/pragmatic_framework/examples/CMakeLists.txt;0;")
add_test(FrameworkCompleteTest "/home/matteo_morgante/TPC/pragmatic_framework/build/bin/test_framework")
set_tests_properties(FrameworkCompleteTest PROPERTIES  PASS_REGULAR_EXPRESSION "FRAMEWORK TEST COMPLETATO" TIMEOUT "30" _BACKTRACE_TRIPLES "/home/matteo_morgante/TPC/pragmatic_framework/examples/CMakeLists.txt;45;add_test;/home/matteo_morgante/TPC/pragmatic_framework/examples/CMakeLists.txt;0;")
