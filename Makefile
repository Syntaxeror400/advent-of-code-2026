# Template from https://makefiletutorial.com/
# Thanks to Job Vranish (https://spin.atomicobject.com/2016/08/26/makefile-c-projects/)
BIN_DIR := ./bin
BUILD_DIR := ./build
SRC_DIRS := ./src

# Find all the C and C++ files we want to compile
SRCS := $(shell find $(SRC_DIRS) -name '*.cpp')
OBJS := $(SRCS:$(SRC_DIRS)/%.cpp=$(BUILD_DIR)/%.o)
COMMON_OBJS := $(filter $(BUILD_DIR)/common/%.o,$(OBJS))
BIN_OBJS := $(filter $(BUILD_DIR)/days/%.o,$(OBJS))
BINS := $(BIN_OBJS:$(BUILD_DIR)/days/%.o=$(BIN_DIR)/%)
DEPS := $(OBJS:.o=.d)

TARGET_NAMES := $(BINS:$(BIN_DIR)/%=%)

# Every folder in ./src will need to be passed to GCC so that it can find header files
INC_DIRS := $(shell find $(SRC_DIRS) -type d)
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

CPPFLAGS := $(INC_FLAGS) -MMD -MP

.PHONY: all
all : $(TARGET_NAMES)

.PHONY: $(TARGET_NAMES)
$(TARGET_NAMES) : % : $(BIN_DIR)/%

# Linking program (default target)
$(BIN_DIR)/%: $(BUILD_DIR)/days/%.o $(COMMON_OBJS)
	@echo Linking $@ ...
	@mkdir -p $(dir $@)
	@$(CXX) $^ -o $@
	@echo "Done !\n"

.SECONDARY:
# Build step for C++ source
$(BUILD_DIR)/%.o: $(SRC_DIRS)/%.cpp
	@echo Building $@ ...
	@mkdir -p $(dir $@)
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

.PHONY: clean
clean:
	@echo Cleaning..."\n"
	@rm -rf $(BUILD_DIR)
	@rm -rf $(BIN_DIR)

.PHONY: print
print:
	@echo Sources : $(SRCS)
	@echo Objects : $(OBJS)
	@echo Commons : $(COMMON_OBJS)
	@echo Bins : $(BINS)

# Include the .d makefiles. The - at the front suppresses the errors of missing
# Makefiles. Initially, all the .d files will be missing, and we don't want those
# errors to show up.
-include $(DEPS)