CXX        := clang++
BASE_FLAGS := -std=c++17 -Wall -Wextra -MMD -MP
LDFLAGS    :=
LDLIBS     :=

DEBUG_FLAGS   := -g -O0 -fno-omit-frame-pointer
RELEASE_FLAGS := -O2 -DNDEBUG

BUILD_DIR     := build
DEBUG_DIR     := $(BUILD_DIR)/debug
RELEASE_DIR   := $(BUILD_DIR)/release

TARGET_DEBUG   := $(DEBUG_DIR)/testPark
TARGET_RELEASE := $(RELEASE_DIR)/testPark

SRCS := $(wildcard *.cpp)

OBJS_DEBUG   := $(patsubst %.cpp,$(DEBUG_DIR)/%.o,$(SRCS))
OBJS_RELEASE := $(patsubst %.cpp,$(RELEASE_DIR)/%.o,$(SRCS))

DEPS := $(OBJS_DEBUG:.o=.d) $(OBJS_RELEASE:.o=.d)

.PHONY: all debug release run rebuild clean

all: release

debug: $(TARGET_DEBUG)

release: $(TARGET_RELEASE)

run: release
	./$(TARGET_RELEASE)

rebuild: clean all

$(TARGET_DEBUG): $(OBJS_DEBUG)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(TARGET_RELEASE): $(OBJS_RELEASE)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(DEBUG_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(BASE_FLAGS) $(DEBUG_FLAGS) -c -o $@ $<

$(RELEASE_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(BASE_FLAGS) $(RELEASE_FLAGS) -c -o $@ $<

-include $(DEPS)

clean:
	rm -rf $(BUILD_DIR)
