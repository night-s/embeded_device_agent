# 1. 定义 Buildroot 和 交叉编译器的路径
BR_PATH = ../buildroot/buildroot-2024.02.1
CC = $(BR_PATH)/output/host/bin/x86_64-linux-gcc

# 2. 编译选项 
CFLAGS = -I./include -Wall -g -std=gnu99

# 3. 自动搜索 src 及其子目录下的所有 .c 文件
SRCS = $(wildcard src/*.c src/*/*.c)
# 将 .c 路径替换为 build/ 目录下的 .o 路径
OBJS = $(SRCS:%.c=build/%.o)

# 4. 目标程序名称和部署路径
TARGET = device_agent
OVERLAY_DIR = ../overlay/usr/bin

# --- 编译规则 ---

all: $(TARGET)

# 链接所有 .o 文件生成最终可执行文件
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) -lpthread
	@echo "==> Compilation Successful: $(TARGET)"

# 编译每个 .c 为 .o 文件，并自动创建对应的 build 子目录
build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# 一键部署命令
deploy: all
	@mkdir -p $(OVERLAY_DIR)
	cp $(TARGET) $(OVERLAY_DIR)/
	@echo "==> Successfully deployed $(TARGET) to $(OVERLAY_DIR)"

# 清理命令
clean:
	rm -rf build $(TARGET)