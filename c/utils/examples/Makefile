all: print-wrong-labels print-random-character

print-wrong-labels: print-wrong-labels.c ../load-db.h ../print-character.h
	gcc -Wall -Wextra -Werror -O2 -o print-wrong-labels print-wrong-labels.c

print-random-character: print-random-character.c ../load-db.h ../print-character.h
	gcc -Wall -Wextra -Werror -O2 -o print-random-character print-random-character.c

clean:
	rm -f print-wrong-labels print-random-character

.PHONY: all clean
