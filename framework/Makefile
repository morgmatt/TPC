# Modern TPC Analysis Framework Makefile
# Supports the new object-oriented structure

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g
ROOTFLAGS = $(shell root-config --cflags --libs)
INCLUDES = -I$(INCDIR)

# Source directories
SRCDIR = src
INCDIR = include
OBJDIR = obj
BINDIR = bin
EXAMPLEDIR = examples

# Create directories if they don't exist
$(shell mkdir -p $(OBJDIR) $(BINDIR))

# Header files
HEADERS = $(wildcard $(INCDIR)/*.hh)

# Source files for the new framework
FRAMEWORK_SOURCES = TPCObjects.cxx TPCTasks.cxx TPCWorkflow.cxx
FRAMEWORK_OBJECTS = $(FRAMEWORK_SOURCES:%.cxx=$(OBJDIR)/%.o)

# Main executables
MAIN_SOURCES = TPCAnalysisExample.cxx
MAIN_OBJECTS = $(MAIN_SOURCES:%.cxx=$(OBJDIR)/%.o)

# All object files
ALL_OBJECTS = $(FRAMEWORK_OBJECTS) $(MAIN_OBJECTS)

# Executables
EXECUTABLES = $(BINDIR)/TPCAnalysis

# Default target
all: $(EXECUTABLES)

# Framework library
$(OBJDIR)/libTPCFramework.a: $(FRAMEWORK_OBJECTS)
	@echo "Creating TPC Framework library..."
	ar rcs $@ $^

# Main executables
$(BINDIR)/TPCAnalysis: $(OBJDIR)/TPCAnalysisExample.o $(OBJDIR)/libTPCFramework.a
	@echo "Building TPCAnalysis..."
	$(CXX) $(CXXFLAGS) -o $@ $< -L$(OBJDIR) -lTPCFramework $(ROOTFLAGS)

# Object files
$(OBJDIR)/%.o: $(SRCDIR)/%.cxx $(HEADERS)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTFLAGS) -c $< -o $@

$(OBJDIR)/%.o: $(EXAMPLEDIR)/%.cxx $(HEADERS)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTFLAGS) -c $< -o $@

# ROOT dictionary generation (if needed)
dict: TPCObjects_dict.cxx TPCTasks_dict.cxx

TPCObjects_dict.cxx: TPCObjects.hh TPCObjectsLinkDef.h
	@echo "Generating ROOT dictionary for TPCObjects..."
	rootcint -f $@ -c $(INCLUDES) $^

TPCTasks_dict.cxx: TPCTasks.hh TPCTasksLinkDef.h
	@echo "Generating ROOT dictionary for TPCTasks..."
	rootcint -f $@ -c $(INCLUDES) $^

# Install target
install: all
	@echo "Installing executables..."
	cp $(EXECUTABLES) /usr/local/bin/ 2>/dev/null || echo "Could not install to /usr/local/bin (try with sudo)"

# Example usage targets
test-drift: $(BINDIR)/TPCAnalysis
	@echo "Running drift velocity analysis example..."
	./$(BINDIR)/TPCAnalysis drift example_data.root

test-charge: $(BINDIR)/TPCAnalysis
	@echo "Running charge analysis example..."
	./$(BINDIR)/TPCAnalysis charge example_data.root

test-tracks: $(BINDIR)/TPCAnalysis
	@echo "Running track analysis example..."
	./$(BINDIR)/TPCAnalysis tracks example_data.root

test-visualize: $(BINDIR)/TPCAnalysis
	@echo "Running visualization example..."
	./$(BINDIR)/TPCAnalysis visualize example_data.root 5

test-full: $(BINDIR)/TPCAnalysis
	@echo "Running full analysis chain..."
	./$(BINDIR)/TPCAnalysis full example_data.root

# Documentation
docs:
	@echo "Generating documentation..."
	doxygen Doxyfile 2>/dev/null || echo "Doxygen not found or Doxyfile missing"

# Development helpers
format:
	@echo "Formatting code..."
	clang-format -i *.cxx *.hh 2>/dev/null || echo "clang-format not available"

lint:
	@echo "Running static analysis..."
	cppcheck --enable=all --std=c++17 *.cxx 2>/dev/null || echo "cppcheck not available"

# Migration helper - converts old analysis files to new format
migrate-old:
	@echo "Creating migration script..."
	@echo "#!/bin/bash" > migrate_analysis.sh
	@echo "# Script to help migrate from old to new framework" >> migrate_analysis.sh
	@echo "echo 'Migration helper created. Edit migrate_analysis.sh to customize.'" >> migrate_analysis.sh
	chmod +x migrate_analysis.sh

# Clean targets
clean:
	@echo "Cleaning object files..."
	rm -f $(OBJDIR)/*.o $(OBJDIR)/*.a

clean-all: clean
	@echo "Cleaning all generated files..."
	rm -f $(EXECUTABLES)
	rm -f *_dict.cxx *_dict.h
	rm -rf $(OBJDIR) $(BINDIR)

# Debug target
debug: CXXFLAGS += -DDEBUG -g3
debug: all

# Performance target
performance: CXXFLAGS += -O3 -march=native -DNDEBUG
performance: all

# Help target
help:
	@echo "TPC Analysis Framework Makefile"
	@echo ""
	@echo "Targets:"
	@echo "  all          - Build all executables"
	@echo "  clean        - Remove object files"
	@echo "  clean-all    - Remove all generated files"
	@echo "  install      - Install executables to system"
	@echo "  docs         - Generate documentation"
	@echo "  dict         - Generate ROOT dictionaries"
	@echo "  format       - Format source code"
	@echo "  lint         - Run static analysis"
	@echo "  debug        - Build with debug symbols"
	@echo "  performance  - Build with optimizations"
	@echo "  migrate-old  - Create migration helper script"
	@echo ""
	@echo "Test targets:"
	@echo "  test-drift     - Test drift velocity analysis"
	@echo "  test-charge    - Test charge analysis"
	@echo "  test-tracks    - Test track analysis"  
	@echo "  test-visualize - Test event visualization"
	@echo "  test-full      - Test full analysis chain"
	@echo ""
	@echo "Usage: make [target] [DATA_FILE=your_data.root]"

# Phony targets
.PHONY: all clean clean-all install docs dict format lint help debug performance
.PHONY: test-drift test-charge test-tracks test-visualize test-full migrate-old
