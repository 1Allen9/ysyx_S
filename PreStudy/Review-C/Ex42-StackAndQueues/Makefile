CFALGS = -g -Wall

SRC = $(wildcard src/**/*.c src/*.c *.c)
HEAD = $(wildcard src/**/*.h src/*.h *.h)
OBJ = $(patsubst %.c,%.o,$(SRC))

STACK: stack_test.o $(HEAD)
	cc $(CFLAGS) $^ -o $@

QUEUE: queue_test.o $(HEAD)
	cc $(CFLAGS) $^ -o $@

all: STACK QUEUE

TARGET = StackAndQueues

$(TARGET): $(SRC) $(HEAD)
	cc $(CFLAGS) $^ -o $@


.PHONY: clean


clean:
	rm -rf $(TARGET) $(OBJ) STACK QUEUE
	rm -rf *core.[0-9]*


