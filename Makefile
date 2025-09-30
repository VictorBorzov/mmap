EXE=01-allocating-memory 02-reading-files 03-ipc 04-exec 04-payload.bin

.PHONY: all
all: $(EXE)

04-payload.bin: 04-payload.o
	objcopy -O binary --only-section=.text ./04-payload.o ./04-payload.bin

04-payload.o: 04-payload.s
	as  -o ./04-payload.o ./04-payload.s

%: %.c
	gcc -static -g -o ./$@ -Wall -Wextra -Wpedantic -Wconversion -Wshadow ./$<
.PHONY: clean
clean:
	rm -rvf $(EXE) ./04-payload.o
