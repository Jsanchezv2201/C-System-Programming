CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic -O2

# Directories
FILE_PROC = file-processing
PROC_MGMT = process-management
TEXT_UTIL = text-utilities

# Targets
FILE_TARGETS = maxtab
PROC_TARGETS = pspid searchstr
TEXT_TARGETS = necho pathmlen

ALL_TARGETS = $(FILE_TARGETS) $(PROC_TARGETS) $(TEXT_TARGETS)

.PHONY: all clean install uninstall test

all: $(ALL_TARGETS)

# File Processing
maxtab: $(FILE_PROC)/maxtab.c
	$(CC) $(CFLAGS) -o $@ $<

# Process Management
pspid: $(PROC_MGMT)/pspid.c
	$(CC) $(CFLAGS) -o $@ $<

searchstr: $(PROC_MGMT)/searchstr.c
	$(CC) $(CFLAGS) -o $@ $<

# Text Utilities
necho: $(TEXT_UTIL)/necho.c
	$(CC) $(CFLAGS) -o $@ $<

pathmlen: $(TEXT_UTIL)/pathmlen.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(ALL_TARGETS) *.o

install: all
	@echo "Installing programs to /usr/local/bin..."
	@for prog in $(ALL_TARGETS); do \
		install -m 755 $$prog /usr/local/bin/; \
	done
	@echo "Installation complete"

uninstall:
	@echo "Removing programs from /usr/local/bin..."
	@for prog in $(ALL_TARGETS); do \
		rm -f /usr/local/bin/$$prog; \
	done
	@echo "Uninstall complete"

test: all
	@echo "=== C System Programming Test Suite ==="
	@echo ""
	@echo "Testing maxtab..."
	@printf "\tone\n\t\ttwo\n\t\t\tthree\n" > test_tabs.txt
	@./maxtab test_tabs.txt
	@rm -f test_tabs.txt
	@echo ""
	@echo "Testing pspid..."
	@./pspid 1 && echo "PID 1 exists" || echo "PID 1 not found"
	@echo ""
	@echo "Testing necho..."
	@./necho 3 5 one two three four five six
	@echo ""
	@echo "Testing pathmlen..."
	@./pathmlen
	@echo ""
	@echo "Testing pathmlen -s..."
	@./pathmlen -s
	@echo ""
	@echo "=== Tests complete ==="
