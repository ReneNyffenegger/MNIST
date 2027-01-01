#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../load-db.h"
#include "../print-character.h"

int main() {

   mnist_train *train = mnist_load_train("../../../db");
   mnist_test  *test  = mnist_load_test ("../../../db");

   if (!train || !test) {
      printf("Could not load data\n");
      free(train);
      free(test);
      return 1;
   }

   srand((unsigned int)time(NULL));

// Pick one random character from each set.
   unsigned int train_idx = (unsigned int)rand() % MNIST_TRAIN_COUNT;
   unsigned int test_idx  = (unsigned int)rand() % MNIST_TEST_COUNT;

   printf("\ntrain:\n");
   print_character(&train->images[train_idx]);

   printf("\nt10k:\n");
   print_character(&test->images[test_idx]);

   free(train);
   free(test);
}
