CFLAGS = -Wall -g

SOURES = $(wildcard src/**/*.c src/*.c)
HEADS = $(wildcard src/**/*.h src/*.h)
OBJECTS = $(patsubst %.c,%.o,$(SOURES))


TARGET = linklist
$(TARGET) : $(OBJECTS) $(HEADS)
	cc ${CFLAGS} -o $@ $^



print:
	echo $(SOURES)
	echo $(OBJECTS)

.PHONY: autotest
# autotest: sh ./tests/runtest.sh
autotest:  
	@./$(TARGET)

leak_test:
	valgrind --leak-check=full ./$(TARGET)

clean:
	rm -rf  $(OBJECTS) ${TARGET}
	rm -rf *core.[0-9]*

