CXX      := clang++
CXXFLAGS := -std=c++23 -O3 -march=native -flto -fuse-ld=lld -DNDEBUG -fno-exceptions -fno-rtti
BIN_DIR  := bin

# Find all .cpp files and map them to bin/<name>
SRCS := $(wildcard *.cpp)
BINS := $(patsubst %.cpp,$(BIN_DIR)/%,$(SRCS))

.PHONY: all clean

all: $(BINS)

# Pattern rule: compiles any <name>.cpp into bin/<name>
$(BIN_DIR)/%: %.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

# Create bin/ only if it doesn't exist
$(BIN_DIR):
	@mkdir -p $@

clean:
	rm -rf $(BIN_DIR)
