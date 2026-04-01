# ==========================================
# COMPILER AND FLAGS
# ==========================================
CC = gcc
# -Wall and -Wextra turn on warnings to catch bugs. -g allows debugging.
# -I flags tell GCC where to look for your .h header files.
CFLAGS = -Wall -Wextra -g -Isrc/assembler -Isrc/iss

# ==========================================
# FILES AND DIRECTORIES
# ==========================================
# Define the build directory and the final executable name
BUILD_DIR = build
EXEC = processor

# List all your .c source files
SRC = src/main.c \
      src/assembler/assembler.c \
      src/iss/iss.c

# Automatically translate "src/%.c" to "build/%.o" for all files
OBJ = $(patsubst src/%.c, $(BUILD_DIR)/%.o, $(SRC))

# ==========================================
# BUILD RULES
# ==========================================
# The default target that runs when you just type 'make'
all: $(EXEC)

# Rule to link all .o files into the final executable in the root folder
$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "=========================================="
	@echo "Build successful! Run with: ./$(EXEC)"
	@echo "=========================================="

# Rule to compile each .c file into a .o object file inside the build folder
$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)  # Automatically creates build/assembler/ and build/iss/
	$(CC) $(CFLAGS) -c $< -o $@

# ==========================================
# UTILITY RULES
# ==========================================
# Cleans up the compiled files so you can start fresh
clean:
	rm -rf $(BUILD_DIR) $(EXEC)

# A helpful test target
run_master_test: $(EXEC)
	./$(EXEC) -a test/masterTest/masterTest -d test/masterTest/masterTest.bin -r test/masterTest/data8.bin