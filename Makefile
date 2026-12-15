.PHONY: all clean cleanlogs bench
all: lab3

compield/%.o: src/%.c include/deque.h include/write.h include/sort.h include/launch.h
	mkdir -p compield
	clang -c -o $@ $< -Wall -Wextra -I include

lab3: compield/main.o compield/deque.o compield/sort.o compield/write.o compield/launch.o | logs
	clang -o   $@ $^

logs:
	mkdir -p logs

clean:
	rm -f lab3 compield/*.o

cleanlogs:
	rm -f logs/*.txt