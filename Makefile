CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -pedantic -Iinclude
SRC     = $(wildcard src/*.c)
OBJ     = $(SRC:.c=.o)
DEP     = $(OBJ:.o=.d)
TARGET  = airline

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# -MMD/-MP write header dependencies, so editing a .h rebuilds its users.
src/%.o: src/%.c
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -f src/*.o src/*.d $(TARGET)

-include $(DEP)

.PHONY: all clean
