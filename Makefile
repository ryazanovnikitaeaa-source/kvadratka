# Makefile — файл для автоматической сборки проекта
# Использование:
#   make          — собрать основную программу (./quadratic)
#   make tests    — собрать и запустить тесты
#   make clean    — удалить скомпилированные файлы

CXX = g++
# -std=c++17  — используем стандарт C++17
# -Wall       — включаем все предупреждения (помогает найти ошибки)
# -Wextra     — дополнительные предупреждения
# -g          — добавляем отладочную информацию (удобно при отладке через gdb)
CXXFLAGS = -std=c++17 -Wall -Wextra -g

TARGET = quadratic
TEST_TARGET = run_tests

all: $(TARGET)

# Сборка основной программы
$(TARGET): main.cpp BigFloat.hpp Parser.hpp Solver.hpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) main.cpp
	@echo "Сборка завершена: ./$(TARGET)"

# Сборка тестов
$(TEST_TARGET): tests.cpp BigFloat.hpp Parser.hpp Solver.hpp
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) tests.cpp

# Запуск тестов
tests: $(TEST_TARGET)
	@echo "Запускаем тесты..."
	./$(TEST_TARGET)

# Очистка
clean:
	rm -f $(TARGET) $(TEST_TARGET)
	@echo "Очистка завершена"

.PHONY: all tests clean
