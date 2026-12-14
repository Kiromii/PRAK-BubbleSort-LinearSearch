CC      = gcc
CFLAGS  = -Wall -Wextra -pedantic -std=c99 -O2
TARGET  = sistem_mahasiswa
OBJS    = main.o sorting.o searching.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c mahasiswa.h sorting.h searching.h
sorting.o: sorting.c sorting.h mahasiswa.h
searching.o: searching.c searching.h mahasiswa.h

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
