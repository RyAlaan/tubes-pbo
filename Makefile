CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
SRC      := $(wildcard src/*.cpp)
OBJ      := $(patsubst src/%.cpp,build/%.o,$(SRC))
TARGET   := build/amr_demo

WEB_DIR  := web
WEB_JS   := $(WEB_DIR)/amr.js

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p build

run: all
	./$(TARGET)

# Build versi browser (WebAssembly). Butuh Emscripten (em++).
$(WEB_JS): $(SRC) $(wildcard include/*.h) $(WEB_DIR)/simulasi_web.cpp \
           $(WEB_DIR)/simulasi_web.h $(WEB_DIR)/bindings.cpp $(WEB_DIR)/build.sh
	./$(WEB_DIR)/build.sh

web: $(WEB_JS)

serve: web
	@echo "Buka http://localhost:8080"
	python3 -m http.server 8080 --directory $(WEB_DIR)

clean:
	rm -rf build $(WEB_JS) $(WEB_DIR)/*.wasm

.PHONY: all run web serve clean
