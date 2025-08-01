# Compiler options
CFLAGS = -Wall -Wextra -g
# Preprocessor options
CPPFLAGS =
# Linker
LDFLAGS = 

# Build the takuzu program
all:
	@cd src; make all
	
# Clean: remove object files
clean:
	@cd src; make clean
	@cd report; make clean

# Help: display usage information
help:
	@cd src; make help

report:
	@cd report; make all

# Declare Phony Targets - avoid conflicts with files of the same name
.PHONY: all clean help report