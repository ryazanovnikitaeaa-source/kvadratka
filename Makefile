# Makefile — сборка проекта
# Использование:
#   make          — собрать основную программу (./quadratic)
#   make tests    — собрать и запустить тесты
#   make clean    — удалить скомпилированные файлы

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

# Заголовочные файлы — если изменится любой, пересобираем
HEADERS = BigFloat.hpp BigFloat_arith.hpp BigFloat_div.hpp Parser.hpp Solver.hpp

TARGET      = quadratic
TEST_TARGET = run_tests

all: $(TARGET)

$(TARGET): main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) main.cpp
	@echo "Готово: ./$(TARGET)"

$(TEST_TARGET): tests.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) tests.cpp

tests: $(TEST_TARGET)
	@echo "Запускаем тесты..."
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)
	@echo "Очищено"

.PHONY: all tests clean
