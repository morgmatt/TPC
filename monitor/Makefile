SRCDIR		= ../src
OBJDIR		= ../obj
BINDIR		= ../bin
EXE 		= T2KMonitor
HEADERS 	= $(wildcard $(SRCDIR)/*.h)
SRCFILES 	= $(wildcard $(SRCDIR)/*.c)
OBJFILES	= $(subst $(SRCDIR),$(OBJDIR),$(SRCFILES:.c=.o))

# ROOT
ROOTCFLAGS 	= $(shell root-config --cflags)
ROOTLIBS   	= $(shell root-config --libs)
ROOTGLIBS  	= $(shell root-config --glibs)
ROOTLDFLAGS	= $(shell root-config --ldflags)

# PYTHON
PYCCFLAGS = $(shell /usr/bin/python3.10-config --embed --cflags) -I/home/matteo_morgante/.local/lib/python3.10/site-packages/numpy/core/include
PYLDFLAGS = $(shell /usr/bin/python3.10-config --embed --ldflags)

# C++ compiler
#CXX        	= g++ -std=c++11 -O2 -lm -lrt -lpthread -fPIE
CXX        	= g++ -std=c++11 -g -lm -lrt -lpthread -fPIE
CXXFLAGS   	= -W -Wall -Wextra -pedantic $(PYCCFLAGS) $(ROOTCFLAGS)
#CXXFLAGS   	= -W -Wall -Wextra -pedantic $(PYCCFLAGS)
LDFLAGS    	= $(PYLDFLAGS) $(ROOTLDFLAGS) $(ROOTLIBS) $(ROOTGLIBS) -lMinuit
#LDFLAGS    	= $(PYLDFLAGS) 

INCLUDES  	= -I$(SRCDIR) $(ROOTCFLAGS)
#INCLUDES  	= -I$(SRCDIR)
CXXFLAGS   	+= $(INCLUDES)

$(info Beginning of compilation)
$(info )
$(info Compiler: $(CXX) $(CXXFLAGS))
$(info )
$(info Linker: $(CXX) $(LDFLAGS))
$(info )
$(info Sources directory: $(SRCDIR))
$(info Sources files: $(SRCFILES))
$(info Objects directory: $(OBJDIR))
$(info Object files: $(OBJFILES))
$(info Binary directory: $(BINDIR))
$(info Executables: $(EXE))
$(info -------------------------------------)

default: build $(EXE)
	@echo "In default rule."

# Build the main executables
$(EXE): $(EXE).o $(OBJFILES)
	@echo ""
	@echo "Linking $@ from $^"
	$(CXX) $(OBJFILES) $< -o $(BINDIR)/$@ $(LDFLAGS)

$(EXE).o: $(EXE).cxx $(OBJFILES)
	@echo ""
	@echo "Compiling $< to $@"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

# Build the objects from the source files.
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@echo ""
	@echo "Compiling $< to $@"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: build
build:
	@mkdir -p $(OBJDIR)
	@mkdir -p $(BINDIR)

.PHONY: clean
clean:
	@echo "Cleaning..."
	rm -f $(OBJDIR)/*.o
	rm -f $(BINDIR)/$(EXE)
