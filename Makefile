CC      = cc
CFLAGS  = -O3
TARGET  = simple_mpiio
SRC     = simple_mpiio.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
