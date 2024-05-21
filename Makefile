CC          = clang++
CFLAGS      = -Wall -Wextra -pedantic -fPIC -std=c++20
DEPS        = $(wildcard include/*.h)
HEADER_DIR  = /usr/include
INCLUDE     = -I./include
INSTALL_DIR = /usr/lib
LDFLAGS     = -shared -lgit2 -lyaml-cpp
OBJ         = $(SRC:$(SRC_DIR)/%.cc=$(OBJ_DIR)/%.o)
OBJ_DIR     = obj
OUT         = libpaket.so
OUT_DIR     = lib
SRC_DIR     = src
SRC         = $(wildcard $(SRC_DIR)/*.cc)

all: setup $(OUT)

setup:
	@mkdir -p $(OUT_DIR) $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cc $(DEPS)
	$(CC) $(CFLAGS) $(INCLUDE) -c -o $@ $<

$(OUT): $(OBJ)
	$(CC) $(CFLAGS) -o $(OUT_DIR)/$@ $(LDFLAGS) $^

install:
	@cp -p $(OUT_DIR)/$(OUT) $(INSTALL_DIR)
	@mkdir -p $(HEADER_DIR)/paket
	@cp -p include/paket/*.h $(HEADER_DIR)/paket

uninstall:
	@rm -f $(INSTALL_DIR)/$(OUT)
	@rm -rf $(HEADER_DIR)/paket

clean:
	rm -f $(OBJ) $(OUT_DIR)/$(OUT)

.PHONY: all clean
