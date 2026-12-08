##
# Terminulator
#
# @file
# @version 0.1


BUILD_DIR := build
CMAKE := cmake
BUILD_TYPE ?= Release

.PHONY: all configure build test run clean

all: build

configure:
	$(CMAKE) -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)

build: configure
	$(CMAKE) --build $(BUILD_DIR)

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure

run: build
	./$(BUILD_DIR)/terminulator

clean:
	rm -rf $(BUILD_DIR)


# end
