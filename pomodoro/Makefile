CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic
SRC_DIR = src
TEST_DIR = test
BUILD_DIR = build

# Unity
UNITY_SRC = $(TEST_DIR)/unity.c
UNITY_OBJ = $(BUILD_DIR)/unity.o

# Source files
SRC_FILES = $(wildcard $(SRC_DIR)/*.c)
MAIN_SRC = $(SRC_DIR)/main.c
SRC_NO_MAIN = $(filter-out $(MAIN_SRC), $(SRC_FILES))
SRC_OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC_NO_MAIN))

# Test files
TEST_FILES = $(filter-out $(TEST_DIR)/test_runner.c $(TEST_DIR)/unity.c, $(wildcard $(TEST_DIR)/*.c))
TEST_RUNNER = $(TEST_DIR)/test_runner.c

# Targets
.PHONY: all test clean

all: pomodoro

pomodoro: $(MAIN_SRC) $(SRC_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(SRC_DIR)/%.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(UNITY_OBJ): $(UNITY_SRC) $(TEST_DIR)/unity.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -Wno-unused-parameter -c -o $@ $<

$(BUILD_DIR)/test_%.o: $(TEST_DIR)/test_%.c $(TEST_DIR)/unity.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -Wno-unused-parameter -I$(TEST_DIR) -I$(SRC_DIR) -c -o $@ $<

test: $(TEST_RUNNER) $(UNITY_OBJ) $(SRC_OBJS) $(patsubst $(TEST_DIR)/%.c, $(BUILD_DIR)/%.o, $(TEST_FILES))
	$(CC) $(CFLAGS) -Wno-unused-parameter -I$(TEST_DIR) -I$(SRC_DIR) -o build/test_runner $(TEST_RUNNER) $(UNITY_OBJ) $(SRC_OBJS) $(patsubst $(TEST_DIR)/%.c, $(BUILD_DIR)/%.o, $(TEST_FILES))
	./build/test_runner

clean:
	rm -rf $(BUILD_DIR) pomodoro.exe
