# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -g

# Исходные файлы
TEST_DIR = tests

# Объектные файлы
TEST_OBJ = $(TEST_DIR)/test_smart_pointers.o

# Исполняемый файл для тестов
TEST_EXEC = test_smart_pointers

# Цели по умолчанию
all: $(TEST_EXEC)

# Сборка тестового исполняемого файла
$(TEST_EXEC): $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ -lgtest -lgtest_main -pthread

# Компиляция тестового файла
$(TEST_OBJ): $(TEST_DIR)/gtests.cpp include/UniquePtr.h include/SharedPtr.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Очистка
clean:
	rm -f $(TEST_OBJ) $(TEST_EXEC)

# Запуск тестов
test: $(TEST_EXEC)
	./$(TEST_EXEC)

# Проверка на утечки памяти
valgrind: $(TEST_EXEC)
	valgrind --leak-check=full ./$(TEST_EXEC)

.PHONY: all clean test valgrind