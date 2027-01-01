#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "../load-db.h"
#include "../print-character.h"

int main(int argc, char *argv[]) {
//
// Print the four known wrongly labelled examples using truecolor grayscale background.
//
// Apply the known label corrections only when asked to with the option --correct.
//
   bool correct_labels = false;
   for (int i = 1; i < argc; ++i) {
      if (strcmp(argv[i], "--correct") == 0) {
         correct_labels = true;
      }
   }

   mnist_train *data = mnist_load_train_ex("../../../db", correct_labels);
   if (!data) {
      printf("Could not load data\n");
      return 1;
   }

   printf("%d images loaded\n", MNIST_TRAIN_COUNT);

   unsigned int wrong[4] = { 10994, 32342, 43454, 59915};
   for (unsigned int j = 0; j < 4; ++j) {
      unsigned int i = wrong[j];
      if (i < MNIST_TRAIN_COUNT) {
         printf("\nwrong label #%u: image %u has label %u\n", j + 1, i, data->labels[i]);
         print_character(&data->images[i]);
      }
   }

   free(data);
}
