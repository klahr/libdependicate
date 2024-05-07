CC          = clang
CFLAGS      = -Wall -Wextra -pedantic -fPIC
DEPS        = $(wildcard ../include/*.h)
INCLUDE     = -I../include
LDFLAGS     = -L../lib -lpaket
OBJ         = $(SRC:%.c=$(OBJ_DIR)/%.o)
OBJ_DIR     = obj
OUT         = tests
OUT_DIR     = bin
SRC_DIR     = .
SRC         = $(wildcard $(SRC_DIR)/*.c)

all: setup $(OUT)

setup:
	@mkdir -p $(OUT_DIR) $(OBJ_DIR)

$(OBJ_DIR)/%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) $(INCLUDE) -c -o $@ $<

$(OUT): $(OBJ)
	$(CC) $(CFLAGS) -o $(OUT_DIR)/$@ $(LDFLAGS) $^

clean:
	rm -f $(OBJ) $(OUT_DIR)/$(OUT)

.PHONY: all clean
