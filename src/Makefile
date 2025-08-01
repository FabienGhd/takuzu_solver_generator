# Compiler options
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
INCL_PATH = ../include

# Source files
SRC = takuzu.c grid.c parser.c heuristics.c generation.c helperHeuristics.c backtracking.c commonOperations.c

# Header files
HEADERS = $(INCL_PATH)/takuzu.h $(INCL_PATH)/grid.h $(INCL_PATH)/parser.h \
          $(INCL_PATH)/heuristics.h $(INCL_PATH)/generation.h \
          $(INCL_PATH)/helperHeuristics.h  $(INCL_PATH)/backtracking.h $(INCL_PATH)/commonOperations.h

# Output binary
OUTPUT = ../takuzu

# Preprocessor options
CPPFLAGS = 

# Linker
LDFLAGS = 

# Build the takuzu program
all: takuzu

# Build takuzu
takuzu: $(SRC) $(HEADERS)
	-$(CC) -o $(OUTPUT) $(CFLAGS) $(SRC) -I$(INCL_PATH)

# Clean: remove object files and the takuzu binary
clean:
	rm -rf *.o ../takuzu

# Help: display usage information
help:
	@echo "Do make all to build, make clean to clean object files. Bye."

# Declare Phony Targets - avoid conflicts with files of the same name
.PHONY: all clean help