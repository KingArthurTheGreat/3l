IDIR = include
SDIR = src
CC = clang
CFLAGS = -Wall -Wextra -I$(IDIR)
BIN = lab3
ODIR = compield

_DEPS = deque.h write.h sort.h
DEPS = $(patsubst %,$(IDIR)/%,$(_DEPS))
_OBJ = main.o deque.o sort.o write.o
OBJ = $(patsubst %,$(ODIR)/%,$(_OBJ))

all: $(BIN)

$(ODIR)/%.o: $(SDIR)/%.c $(DEPS)
	mkdir -p $(ODIR)
	$(CC) -c -o $@ $< $(CFLAGS)

$(BIN): $(OBJ)
	$(CC) -o $@ $^

.PHONY: all clean
clean:
	rm -f $(BIN) $(OBJ)
