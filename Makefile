CC		= gcc
CFLAGS	= -Wall
RM 		= rm -f
OUT_EXE	= solsoi

FILES 	= \
	solsoi.c \
	lexer.c

default: build

build: $(FILES)
	$(CC) $(CFLAGS) -o $(OUT_EXE) $(FILES)

clean: $(RM) *.o Solsoi

rebuild: clean build