CC      ?= gcc
CFLAGS  ?= -Wall -Wextra -std=c11 -g
TARGET  := main

SRCS := main.c fcfs.c round-robin.c srtf.c
OBJS := $(SRCS:.c=.o)
HDRS := main.h fcfs.h round-robin.h srtf.h

OUTPUTS := XINA_FCFS.txt XINA_RR.txt XINA_SRTF.txt

.PHONY: all run clean distclean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

cleanall: clean
	rm -f $(OUTPUTS)
