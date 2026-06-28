CC      = gcc
NASM    = nasm
# C:/se/nasm.exe

CFLAGS ?= -O2 -g

CFLAGS += -std=gnu99

CFLAGS += -m32 -no-pie -fno-pie -Wall -Werror -Wformat-security -Wignored-qualifiers -Winit-self \
	-Wswitch-default -Wpointer-arith -Wtype-limits -Wempty-body \
	-Wstrict-prototypes -Wold-style-declaration -Wold-style-definition \
	-Wmissing-parameter-type -Wmissing-field-initializers -Wnested-externs \
	-Wstack-usage=4096 -Wmissing-prototypes -Wfloat-equal \
	-fsanitize=undefined -fsanitize-undefined-trap-on-error

LDLIBS = -lm


.PHONY: all clean test

all: integral

integral: main.o root.o integral.o options.o functions.o graphs.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

main.o: main.c root.h integral.h functions.h
	$(CC) $(CFLAGS) -c main.c

root.o: root.c root.h functions.h
	$(CC) $(CFLAGS) -c root.c

integral.o: integral.c integral.h functions.h
	$(CC) $(CFLAGS) -c integral.c

options.o: options.c options.h functions.h root.h integral.h
	$(CC) $(CFLAGS) -c options.c

functions.o: functions.c functions.h
	$(CC) $(CFLAGS) -c functions.c

graphs.o: graphs.asm
	$(NASM) -f elf32 graphs.asm -o graphs.o
#$(NASM) -f win32 graphs.asm -o graphs.o

test: integral
	./integral -R 4:5:1.0:3.0:0.0001:1.90878
	./integral -R 4:6:-2.0:0.0:0.0001:-0.84020
	./integral -R 5:6:-9.0:-2.0:0.0001:-4.91584
	./integral -I 4:-2.0:2.0:0.0001:6.6667
	./integral -I 5:-4.0:-2.5:0.0001:-5.64
	./integral -I 6:2.0:6.0:0.0001:15.2


# del *.o *.exe для винды
clean:
	rm -f *.o integral

