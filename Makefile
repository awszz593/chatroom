# chatroom —— Linux 多线程/多进程网络聊天室
# 目标等级：良（自查表第 1-14 项）
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -O2 -g -Iinclude -D_GNU_SOURCE
LDFLAGS :=
LDLIBS  := -pthread

# 第 11 项 图形界面：make TUI=1 启用 ncurses（需 libncurses-dev）
TUI     ?= 0
ifeq ($(TUI),1)
CFLAGS  += -DWITH_TUI
LDLIBS  += -lncurses
endif

SRC_DIR := src
BUILD   := build
BIN     := $(BUILD)/chatroom

SRCS := $(shell find $(SRC_DIR) -name '*.c')
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD)/%.o,$(SRCS))

.PHONY: all clean run debug tui help

all: $(BIN)

$(BIN): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(OBJS) -o $@ $(LDFLAGS) $(LDLIBS)

$(BUILD)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(BIN)

tui:
	$(MAKE) TUI=1 all

debug: CFLAGS += -fsanitize=address,undefined -O0
debug: LDFLAGS += -fsanitize=address,undefined
debug: clean all

clean:
	rm -rf $(BUILD)

help:
	@echo "make        默认构建 -> build/chatroom"
	@echo "make run    构建并运行"
	@echo "make tui    启用 ncurses 界面构建"
	@echo "make debug  带 ASan/UBSan 的调试构建"
	@echo "make clean  清理产物"
