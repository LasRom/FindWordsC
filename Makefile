# Задаем компилятор C для задач 1-5.
CC = gcc
# Задаем компилятор C++ для задачи 6 с EasyX.
CXX = g++
# Задаем общие флаги компиляции для C.
CFLAGS = -std=c11 -Wall -Wextra -pedantic
# Задаем общие флаги компиляции для C++.
CXXFLAGS = -std=c++17 -Wall -Wextra
# Задаем каталог для исполняемых файлов.
BIN_DIR = bin
# Задаем каталог для создаваемых файлов результатов.
OUT_DIR = out
# Задаем флаги линковки EasyX для MinGW под Windows.
EASYX_LIBS = -leasyx -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32

# Помечаем цели как служебные, чтобы make не путал их с файлами.
.PHONY: all prepare task1 task2 task3 task4 task5 task6 run-task1 run-task2 run-task3 run-task4 run-task5 run-task6 clean

# Собираем все исполняемые файлы задач одной командой.
all: prepare task1 task2 task3 task4 task5 task6

# Создаем выходные каталоги перед сборкой.
prepare:
	if not exist $(BIN_DIR) mkdir $(BIN_DIR)
	if not exist $(OUT_DIR) mkdir $(OUT_DIR)

# Собираем отдельный исполняемый файл для задачи 1.
task1: prepare
	$(CC) $(CFLAGS) tasks\task1\main.c -o $(BIN_DIR)\task1.exe

# Собираем отдельный исполняемый файл для задачи 2.
task2: prepare
	$(CC) $(CFLAGS) tasks\task2\main.c -o $(BIN_DIR)\task2.exe

# Собираем отдельный исполняемый файл для задачи 3.
task3: prepare
	$(CC) $(CFLAGS) tasks\task3\main.c -o $(BIN_DIR)\task3.exe

# Собираем отдельный исполняемый файл для задачи 4.
task4: prepare
	$(CC) $(CFLAGS) tasks\task4\main.c -o $(BIN_DIR)\task4.exe

# Собираем отдельный исполняемый файл для задачи 5.
task5: prepare
	$(CC) $(CFLAGS) tasks\task5\main.c -o $(BIN_DIR)\task5.exe

# Собираем отдельный исполняемый файл для задачи 6 с EasyX.
task6: prepare
	$(CXX) $(CXXFLAGS) tasks\task6\main.cpp -o $(BIN_DIR)\task6.exe $(EASYX_LIBS)

# Собираем и запускаем задачу 1 одной командой.
run-task1: task1
	$(BIN_DIR)\task1.exe

# Собираем и запускаем задачу 2 одной командой.
run-task2: task2
	$(BIN_DIR)\task2.exe

# Собираем и запускаем задачу 3 одной командой.
run-task3: task3
	$(BIN_DIR)\task3.exe

# Собираем и запускаем задачу 4 одной командой.
run-task4: task4
	$(BIN_DIR)\task4.exe

# Собираем и запускаем задачу 5 одной командой.
run-task5: task5
	$(BIN_DIR)\task5.exe

# Собираем и запускаем задачу 6 одной командой.
run-task6: task6
	$(BIN_DIR)\task6.exe

# Удаляем созданные исполняемые файлы и текстовые результаты.
clean:
	if exist $(BIN_DIR)\*.exe del /Q $(BIN_DIR)\*.exe
	if exist $(OUT_DIR)\task*_result.txt del /Q $(OUT_DIR)\task*_result.txt
