# Compilers
CC = gcc
CXX = g++

# Compiler flags
CFLAGS = -g -Wall
CXXFLAGS = -g -Wall

# Directories
SRCDIR = .
OBJDIR = obj
BINDIR = bin

# Automatically find all .c and .cpp files in the project directories
CSOURCES = $(wildcard *.c) \
           $(wildcard crypto/*.c) \
           $(wildcard third_party/*.c) \
           $(wildcard third_party/dilithium/dilithium_wrapper.c) \
           $(wildcard third_party/dilithium/ref/*.c) \
           $(wildcard smart_meter/*.c) \
           $(wildcard fog_node/*.c) \
           $(wildcard control_center/*.c)

# Exclude test and nistkat directories from Dilithium build
CSOURCES := $(filter-out third_party/dilithium/ref/test/%, $(CSOURCES))
CSOURCES := $(filter-out third_party/dilithium/ref/nistkat/%, $(CSOURCES))

CPPSOURCES = $(filter-out third_party/ntt_test.cpp, $(wildcard *.cpp) \
             $(wildcard crypto/*.cpp) \
             $(wildcard third_party/*.cpp) \
             $(wildcard smart_meter/*.cpp) \
             $(wildcard fog_node/*.cpp) \
             $(wildcard control_center/*.cpp))

# NTT unit test source
NTT_TEST_SRC = third_party/ntt_test.cpp third_party/ntt.cpp third_party/ntt_negacyclic.cpp
NTT_TEST_OBJ = $(NTT_TEST_SRC:.cpp=.o)
NTT_TEST_BIN = bin/ntt_test


SOURCES = $(CSOURCES) $(CPPSOURCES)

# Replace .c/.cpp with .o to create the list of object files
OBJECTS = $(patsubst %.c, $(OBJDIR)/%.o, $(CSOURCES)) \
          $(patsubst %.cpp, $(OBJDIR)/%.o, $(CPPSOURCES))

# Executable name
EXECUTABLE = $(BINDIR)/smart_grid_sim

# Default target: 'all' is the first target, so it runs by default
all: $(EXECUTABLE)

.PHONY: ntt_test
ntt_test: $(NTT_TEST_BIN)

$(NTT_TEST_BIN): $(NTT_TEST_SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^


# Link the executable from all the object files (use g++ for C++ linkage)
$(EXECUTABLE): $(OBJECTS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Linking complete. Executable is at $(EXECUTABLE)"

# Compile C source files
$(OBJDIR)/%.o: %.c
	@mkdir -p $(@D)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c -o $@ $<

# Compile C++ source files
$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(@D)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Clean up build files (object files and the final executable)
clean:
	@echo "Cleaning up build files..."
	rm -rf $(OBJDIR) $(BINDIR)
	@echo "Clean complete."

# Phony targets are targets that don't represent actual files
.PHONY: all clean
