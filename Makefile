.DEFAULT_GOAL := all

CC ?= gcc
GDB ?= gdb
CFLAGS ?= -std=c17 -g -Wall -Wextra -pedantic
LDLIBS ?=

BUILD_DIR := build
TCP_PROGRAMS := server-tcp client-tcp
UDP_PROGRAMS := server-udp client-udp
PROGRAMS := $(TCP_PROGRAMS) $(UDP_PROGRAMS)
EXECUTABLES := $(addprefix $(BUILD_DIR)/,$(PROGRAMS))
OBJECTS := $(addprefix $(BUILD_DIR)/,$(addsuffix .o,$(PROGRAMS)))

.PHONY: all clean tcp udp debug-server-tcp debug-client-tcp debug-server-udp debug-client-udp
.SECONDARY: $(OBJECTS)

all: $(BUILD_DIR) tcp udp

tcp: $(BUILD_DIR) $(addprefix $(BUILD_DIR)/,$(TCP_PROGRAMS))

udp: $(BUILD_DIR) $(addprefix $(BUILD_DIR)/,$(UDP_PROGRAMS))

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%: $(BUILD_DIR)/%.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< $(LDLIBS) -o $@

debug-server-tcp: $(BUILD_DIR)/server-tcp
	$(GDB) ./$(BUILD_DIR)/server-tcp

debug-client-tcp: $(BUILD_DIR)/client-tcp
	$(GDB) ./$(BUILD_DIR)/client-tcp

debug-server-udp: $(BUILD_DIR)/server-udp
	$(GDB) ./$(BUILD_DIR)/server-udp

debug-client-udp: $(BUILD_DIR)/client-udp
	$(GDB) ./$(BUILD_DIR)/client-udp

clean:
	rm -rf $(BUILD_DIR)
