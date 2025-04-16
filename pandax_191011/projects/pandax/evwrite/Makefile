SRCDIR		= ./src
OBJDIR		= ./obj
BINDIR		= ./.
INCDIR		= ./inc
EXE 		= evwriter
HEADERS 	= $(wildcard $(INCDIR)/*.h)
SRCFILES 	= $(wildcard $(SRCDIR)/*.c)
OBJFILES	= $(subst $(SRCDIR),$(OBJDIR),$(SRCFILES:.c=.o))

# C++ compiler
#CXX        	= g++ -std=c++11 -O2 -lm -lrt -lpthread -fPIE
CXX        	= g++ -std=c++11 -g -lm -lrt -lpthread -fPIE
#CXXFLAGS   	= -W -Wall -Wextra -pedantic $(PYCCFLAGS) $(ROOTCFLAGS)
CXXFLAGS   	= -W -Wall -Wextra -pedantic 
#LDFLAGS    	= $(PYLDFLAGS) $(ROOTLDFLAGS) $(ROOTLIBS) $(ROOTGLIBS) -lMinuit
LDFLAGS    	= 

INCLUDES  	= -I$(INCDIR)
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
#$(EXE): $(OBJDIR)/$(EXE).o $(OBJFILES)
$(EXE): $(OBJFILES)
	@echo ""
	@echo "Linking $@ from $^"
	$(CXX) $(OBJFILES) -o $(BINDIR)/$@ $(LDFLAGS)
	#$(CXX) $(OBJFILES) $< -o $(BINDIR)/$@ $(LDFLAGS)

#$(EXE).o: $(EXE).cxx $(OBJFILES)
#$(OBJDIR)/$(EXE).o: $(SRCDIR)/$(EXE).c $(OBJFILES)
	#@echo ""
	#@echo "Compiling $< to $@"
	#@$(CXX) $(CXXFLAGS) -c $< -o $@

# Build the objects from the source files.
#$(OBJDIR)/%.o: $(SRCDIR)/%.c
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
