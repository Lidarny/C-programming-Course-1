CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -O2 -MMD -MP
OBJ     = main.o game.o ui.o wordlist.o utf8.o
TARGET  = wordle

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ) $(TARGET) *.d

.PHONY: all clean

-include $(OBJ:.o=.d)