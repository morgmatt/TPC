# ===================================
# 🚂 TPC Pragmatic Framework Makefile
# ===================================

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++11 -Wall -O2

# ROOT configuration
ROOTCFLAGS = $(shell root-config --cflags)
ROOTLDFLAGS = $(shell root-config --ldflags)
ROOTLIBS = $(shell root-config --libs)

# Include paths
INCLUDES = -I. -Icore -Itables -Itasks -Iutils

# Source directories
COREDIR = core
TABLESDIR = tables
TASKSDIR = tasks
EXAMPLESDIR = examples
UTILSDIR = utils

# Header dependencies
CORE_HEADERS = $(COREDIR)/TPCTask.hh $(COREDIR)/DataManager.hh $(COREDIR)/Workflow.hh
TABLE_HEADERS = $(TABLESDIR)/HitsTable.hh $(TABLESDIR)/WaveformsTable.hh $(TABLESDIR)/WaveformQualityTable.hh
TASK_HEADERS = $(TASKSDIR)/DriftVelocityTask.hh $(TASKSDIR)/HitFinderTask.hh $(TASKSDIR)/LegacyDataReaderTask.hh $(TASKSDIR)/WaveformQualityAnalysisTask.hh $(TASKSDIR)/PulseExtractionTask.hh
ALL_HEADERS = $(CORE_HEADERS) $(TABLE_HEADERS) $(TASK_HEADERS) TPCFramework.hh

# Executable targets
EXAMPLES = test_workflow test_multi_task test_framework test_legacy_reader
EXAMPLE_SOURCES = $(EXAMPLESDIR)/test_workflow.cxx $(EXAMPLESDIR)/test_multi_task.cxx

# Object files for libraries
TABLE_OBJECTS = $(TABLESDIR)/WaveformsTable.o $(UTILSDIR)/Log.o
TASK_OBJECTS = 
ALL_OBJECTS = $(TABLE_OBJECTS)

# ===================================
# 🎯 MAIN TARGETS
# ===================================

all: $(EXAMPLES)
	@echo "✅ Tutti gli esempi compilati con successo!"

# Object file compilation rules
$(TABLESDIR)/%.o: $(TABLESDIR)/%.cxx $(TABLE_HEADERS)
	@echo "🔧 Compilando tabella $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -c $< -o $@

$(UTILSDIR)/%.o: $(UTILSDIR)/%.cpp 
	@echo "🔧 Compilando utility $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -c $< -o $@

$(TASKSDIR)/%.o: $(TASKSDIR)/%.cxx $(ALL_HEADERS)
	@echo "🔧 Compilando task $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -c $< -o $@

# Test del workflow base
test_workflow: $(EXAMPLESDIR)/test_workflow.cxx $(ALL_HEADERS)
	@echo "🔧 Compilando test workflow base..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -o $@ $< $(ROOTLDFLAGS) $(ROOTLIBS)

# Test del workflow multi-task
test_multi_task: $(EXAMPLESDIR)/test_multi_task.cxx $(ALL_HEADERS)
	@echo "🔧 Compilando test workflow multi-task..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -o $@ $< $(ROOTLDFLAGS) $(ROOTLIBS)

# Test completo del framework
test_framework: examples/test_framework_main.cxx $(ALL_HEADERS)
	@echo "🔧 Compilando test completo framework..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -o $@ $< $(ROOTLDFLAGS) $(ROOTLIBS)

# Test LegacyDataReaderTask
test_legacy_reader: $(EXAMPLESDIR)/test_legacy_reader.cpp $(ALL_HEADERS) $(ALL_OBJECTS)
	@echo "🔧 Compilando test LegacyDataReaderTask..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(ROOTCFLAGS) -o $@ $< $(ALL_OBJECTS) $(ROOTLDFLAGS) $(ROOTLIBS)

# ===================================
# 🧹 UTILITY TARGETS
# ===================================

clean:
	@echo "🧹 Pulizia file compilati..."
	rm -f $(EXAMPLES) test_framework_main
	rm -f $(ALL_OBJECTS)
	@echo "✅ Pulizia completata!"

# Esegue tutti i test
test: $(EXAMPLES)
	@echo ""
	@echo "🚂 ===== ESECUZIONE TEST COMPLETI ====="
	@echo ""
	@echo "🔧 Test 1: Workflow Base"
	@echo "------------------------"
	./test_workflow
	@echo ""
	@echo "🔧 Test 2: Workflow Multi-Task"
	@echo "------------------------------"
	./test_multi_task
	@echo ""
	@echo "✅ Tutti i test completati con successo!"

# Test rapido (solo compilazione)
check: $(EXAMPLES)
	@echo "✅ Compilazione verificata - tutti i test sono pronti!"

# ===================================
# 📋 INFORMATION TARGETS
# ===================================

info:
	@echo "🚂 === TPC PRAGMATIC FRAMEWORK ==="
	@echo ""
	@echo "📁 Struttura del progetto:"
	@echo "  core/     - Componenti base (TPCTask, Workflow, DataManager)"
	@echo "  tables/   - Tabelle dati (HitsTable, ...)"
	@echo "  tasks/    - Task di analisi (DriftVelocityTask, HitFinderTask, ...)"
	@echo "  examples/ - Esempi e test"
	@echo "  utils/    - Utilità varie"
	@echo ""
	@echo "🎯 Target disponibili:"
	@echo "  all              - Compila tutti gli esempi"
	@echo "  test_workflow    - Compila test workflow base"
	@echo "  test_multi_task  - Compila test workflow multi-task"
	@echo "  test_framework   - Compila test completo framework"
	@echo "  test             - Compila ed esegue tutti i test"
	@echo "  check            - Controlla che tutto compili"
	@echo "  clean            - Pulisce file compilati"
	@echo "  structure        - Mostra struttura dettagliata"
	@echo "  info             - Mostra questa informazione"
	@echo ""
	@echo "🔧 Uso tipico:"
	@echo "  make test        # Compila e testa tutto"
	@echo "  make check       # Solo compilazione"
	@echo "  make clean       # Pulizia"

# Mostra struttura dettagliata
structure:
	@echo "🏗️  === STRUTTURA FRAMEWORK ==="
	@find . -name "*.hh" -o -name "*.cxx" -o -name "*.md" | grep -v "^\./\." | sort
	@echo ""
	@echo "📊 Statistiche:"
	@echo "  Header files: $$(find . -name "*.hh" | wc -l)"
	@echo "  Source files: $$(find . -name "*.cxx" | wc -l)"
	@echo "  Cartelle: $$(find . -type d | grep -v "^\.$" | wc -l)"

# ===================================
# 🔧 DEVELOPMENT TARGETS
# ===================================

# Controlla dipendenze header
deps:
	@echo "🔍 Analisi dipendenze header..."
	@for header in $(ALL_HEADERS); do \
		echo "📄 $$header:"; \
		grep -H "^#include" $$header || echo "  (nessun include)"; \
		echo ""; \
	done

# ===================================
# 📝 PHONY TARGETS
# ===================================

.PHONY: all clean test check info structure deps

# ===================================
# 🎯 DEFAULT TARGET
# ===================================

.DEFAULT_GOAL := all
