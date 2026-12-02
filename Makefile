CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = cmdcalc
SRCS = main.c functions.c
OBJS = $(SRCS:.c=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJS): functions.h

%.0: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(ARGS)
clean:
	rm -f $(OBJS) $(TARGET)
