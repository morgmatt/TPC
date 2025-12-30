# ===================================
# TPC Framework - Makefile
# ===================================

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++11 -Wall -O2

# ROOT configuration
ROOTCFLAGS = $(shell root-config --cflags)
ROOTLDFLAGS = $(shell root-config --ldflags)
ROOTLIBS = $(shell root-config --libs)

# Include paths
INCLUDES = -I. -Icore -Itables -Itasks

# Framework umbrella header and common objects
FRAMEWORK_HDR = TPCFramework.hh
OBJECTS = $(BUILDDIR)/WaveformsTable.o $(BUILDDIR)/Log.o

# Source directories
COREDIR = core
TABLESDIR = tables
TASKSDIR = tasks
BUILDDIR = build

# ===================================
# MAIN TARGET
# ===================================

all: $(BUILDDIR)/test_legacy_reader $(BUILDDIR)/test_load_waveforms
	@echo "Compilation completed!"

# Object file compilation rules
$(BUILDDIR)/WaveformsTable.o: $(TABLESDIR)/WaveformsTable.cpp $(FRAMEWORK_HDR)
	@mkdir -p $(BUILDDIR)
	@echo "Compiling WaveformsTable..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -c $(TABLESDIR)/WaveformsTable.cpp -o $@

$(BUILDDIR)/Log.o: $(COREDIR)/Log.cpp $(FRAMEWORK_HDR)
	@mkdir -p $(BUILDDIR)
	@echo "Compiling Log..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -c $(COREDIR)/Log.cpp -o $@

# Test LegacyDataReaderTask
$(BUILDDIR)/test_legacy_reader: test_legacy_reader.cpp $(FRAMEWORK_HDR) $(OBJECTS)
	@echo "Compiling test_legacy_reader..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -o $@ \
		test_legacy_reader.cpp $(OBJECTS) \
		$(ROOTLDFLAGS) $(ROOTLIBS)

# Test Load WaveformsTable
$(BUILDDIR)/test_load_waveforms: test_load_waveforms.cpp $(FRAMEWORK_HDR) $(OBJECTS)
	@echo "Compiling test_load_waveforms..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -o $@ \
		test_load_waveforms.cpp $(OBJECTS) \
		$(ROOTLDFLAGS) $(ROOTLIBS)

# ===================================
# UTILITY TARGETS
# ===================================

clean:
	@echo "Cleaning up..."
	rm -rf $(BUILDDIR)
	@echo "Cleanup completed!"

run: $(BUILDDIR)/test_legacy_reader
	@echo "Running test_legacy_reader..."
	./$(BUILDDIR)/test_legacy_reader

# Help
help:
	@echo "Makefile targets:"
	@echo "  make              - Compile the project"
	@echo "  make clean        - Clean compiled files"
	@echo "  make run          - Run the test"
	@echo "  make help         - Show this message"

.PHONY: all clean run help
