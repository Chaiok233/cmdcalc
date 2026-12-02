#Настройка проекта
CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = cmdcalc
SRCS = main.c functions.c
OBJS = $(SRCS:.c=.o)

#Защита от повтора
.PHONY: all clean run

#что должно запуститься
all: $(TARGET)

#сборка программы
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

#при изменение заголовочного файла прога будет пересобранна
$(OBJS): functions.h

#из .c сделать .o
%.0: %.c
	$(CC) $(CFLAGS) -c $< -o $@

#запуск программы, а также команда на удаление мусора
run: $(TARGET)
	./$(TARGET) $(ARGS)
clean:
	rm -f $(OBJS) $(TARGET)
