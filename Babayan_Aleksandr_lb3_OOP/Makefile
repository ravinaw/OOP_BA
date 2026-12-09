# Компилятор и флаги
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -g \
            -fsanitize=address,undefined -MMD -MP

# Имя исполняемого файла
TARGET   := strategy_game

# Папка для объектных файлов
BUILD_DIR := build

# Все .cpp в текущей папке (автоматически подхватит новые файлы)
SRCS := $(wildcard *.cpp)
OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

# Цели
.PHONY: all clean run

all: $(TARGET)

# Линковка
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Компиляция каждого .cpp в .o
$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Создать папку build, если её нет
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Запуск
run: $(TARGET)
	./$(TARGET)

# Очистка
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Подключение зависимостей (заголовочных файлов)
-include $(DEPS)