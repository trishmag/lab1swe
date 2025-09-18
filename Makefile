CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRCS = list/list.c main.c
OBJS = $(SRCS:.c=.o)
TARGET = list

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) $(OBJS)
