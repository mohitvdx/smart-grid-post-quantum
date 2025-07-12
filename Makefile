# Compiler
CC = gcc

# Compiler flags
# -g: Add debugging information
# -Wall: Turn on all standard warnings
CFLAGS = -g -Wall

# Directories
SRCDIR = .
OBJDIR = obj
BINDIR = bin

# Automatically find all .c files in the project directories
SOURCES = $(wildcard *.c) \
          $(wildcard crypto/*.c) \
          $(wildcard third_party/*.c) \
          $(wildcard smart_meter/*.c) \
          $(wildcard fog_node/*.c) \
          $(wildcard control_center/*.c)

# Replace .c with .o to create the list of object files
OBJECTS = $(patsubst %.c, $(OBJDIR)/%.o, $(SOURCES))

# Executable name
EXECUTABLE = $(BINDIR)/smart_grid_sim

# Default target: 'all' is the first target, so it runs by default
all: $(EXECUTABLE)

# Link the executable from all the object files
$(EXECUTABLE): $(OBJECTS)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "Linking complete. Executable is at $(EXECUTABLE)"

# Compile each source file into an object file
$(OBJDIR)/%.o: %.c
	@mkdir -p $(@D)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c -o $@ $<

# Clean up build files (object files and the final executable)
clean:
	@echo "Cleaning up build files..."
	rm -rf $(OBJDIR) $(BINDIR)
	@echo "Clean complete."

# Phony targets are targets that don't represent actual files
.PHONY: all clean
