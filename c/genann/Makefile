all: train test

train: train.c genann.c genann.h byte-to-double.h ../utils/load-db.h
	gcc -Wall -Wextra -Werror -O2 -o train train.c genann.c -lm

test: test.c genann.c genann.h byte-to-double.h ../utils/load-db.h
	gcc -Wall -Wextra -Werror -O2 -o test test.c genann.c -lm

clean:
	rm -f train test

.PHONY: all clean
