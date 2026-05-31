# Makefile — сборка проекта
# Использование:
#   make          — собрать основную программу (./quadratic)
#   make tests    — собрать и запустить тесты
#   make clean    — удалить скомпилированные файлы

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

# Заголовочные файлы — если изменится любой, пересобираем
HEADERS = src/BigFloat.hpp src/BigFloat_arith.hpp src/BigFloat_div.hpp \
          src/Parser.hpp src/Solver.hpp

TARGET      = quadratic
TEST_TARGET = run_tests

all: $(TARGET)

$(TARGET): src/main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -I src -o $(TARGET) src/main.cpp
	@echo "Готово: ./$(TARGET)"

$(TEST_TARGET): tests/tests.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -I src -o $(TEST_TARGET) tests/tests.cpp

tests: $(TEST_TARGET)
	@echo "Запускаем тесты..."
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)
	@echo "Очищено"

.PHONY: all tests clean
