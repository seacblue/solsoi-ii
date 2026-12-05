CC		= gcc
CFLAGS	= -Wall
RM 		= rm -f
OUT_EXE	= solsoi

FILES 	= \
	src/solsoi.c \
	src/context.c \
	src/error.c \
	src/lexer.c \
	src/parser.c

default: build

build: $(FILES)
	$(CC) $(CFLAGS) -o $(OUT_EXE) $(FILES)

clean: $(RM) *.o Solsoi

rebuild: clean build