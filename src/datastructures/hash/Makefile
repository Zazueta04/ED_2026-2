cflags = -Wall -Werror -std=c99 -O2 -c
source = $(wildcard *.c)
source_o = $(source:.c=.o)
output = ../../../lib/libHashQ.a

build :
	gcc $(cflags) $(source)
	-rm "$(output)"
	ar rcs $(output) $(source_o)
	@echo "Compilo Exitosamente!!!"
