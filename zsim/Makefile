# CPU Simulator Makefile
# 用于编译和运行简单的CPU模拟器

# 编译器设置
CC = g++
CFLAGS = -Wall -Wextra -O2
DEBUG_FLAGS = -g -DDEBUG

# 目标文件
TARGET = zsim
SRC = main.cpp
OBJ = $(SRC:.c=.o)

# 默认目标
all: $(TARGET)

# 编译主程序
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "编译成功: $(TARGET)"

# 编译对象文件
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# 调试版本
debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)
	@echo "调试版本编译完成"

# 运行程序
run: $(TARGET)
	@echo "运行CPU模拟器..."
	./$(TARGET)

# 清理编译文件
clean:
	rm -f $(TARGET) $(OBJ) *.out
	@echo "清理完成"