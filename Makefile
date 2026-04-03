CXX = g++
CXXFLAGS = -std=c++11 -Isrc -Itest/mocks -I.pio/libdeps/native/Unity/src

SRC = $(wildcard src/*.h)
TEST_SRC = $(wildcard test/*.cpp)
TEST_BIN = test_runner

.PHONY: test coverage clean

test: $(TEST_BIN)
	./$(TEST_BIN)

coverage:
	bash scripts/coverage.sh

$(TEST_BIN): test/test_all.cpp test/mocks/TFT_eSPI.h
	$(CXX) $(CXXFLAGS) -o $@ test/test_all.cpp .pio/libdeps/native/Unity/src/unity.c -lstdc++

clean:
	rm -f $(TEST_BIN)
