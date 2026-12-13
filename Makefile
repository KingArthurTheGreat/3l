IDIR = include
SDIR = src
CC = clang
CFLAGS = -Wall -Wextra -I$(IDIR)
BIN = lab3
ODIR = compield

_DEPS = deque.h write.h sort.h launch.h
DEPS = $(patsubst %,$(IDIR)/%,$(_DEPS))
_OBJ = main.o deque.o sort.o write.o launch.o
OBJ = $(patsubst %,$(ODIR)/%,$(_OBJ))

all: $(BIN)

$(ODIR)/%.o: $(SDIR)/%.c $(DEPS)
	mkdir -p $(ODIR)
	$(CC) -c -o $@ $< $(CFLAGS)

$(BIN): $(OBJ) | logs
	$(CC) -o $@ $^

logs:
	mkdir -p logs

.PHONY: all clean cleanlogs
clean:
	rm -f $(BIN) $(OBJ)

cleanlogs:
	rm -f logs/*.txt