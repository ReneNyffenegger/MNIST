#include <stdio.h>
#include <stdlib.h>

#include "genann.h"
#include "byte-to-double.h"

int main(int argc, char **argv) {
//
// Require the model to evaluate as a positional argument.
//
   if (argc != 2) {
      fprintf(stderr, "Usage: %s model.ann\n", argv[0]);
      return 1;
   }

   mnist_test *test_set = mnist_load_test("../../db");

   if (!test_set) {
      printf("Could not load test set\n");
      return 1;
   }

//
// Read the requested network saved by train.
//
   FILE *fp = fopen(argv[1], "r");
   if (!fp) {
      fprintf(stderr, "Could not open %s for reading\n", argv[1]);
      free(test_set);
      return 1;
   }
   genann *nn = genann_read(fp);
   fclose(fp);

   if (!nn) {
      fprintf(stderr, "Could not read %s\n", argv[1]);
      free(test_set);
      return 1;
   }
//
// Size the input buffer for one MNIST image.
//
   double inputs[MNIST_IMAGE_DIM * MNIST_IMAGE_DIM];
   int nof_success = 0;

   for (int test = 0; test < MNIST_TEST_COUNT; test++) {
      image_to_doubles(&test_set->images[test], inputs);

      double const *prediction = genann_run(nn, inputs);

      double max = prediction[0];
      int ppp = 0;

      for (int i = 1; i<10; i++) {
         if (max < prediction[i]) {
            max = prediction[i];
            ppp = i;
         }
      }

      if (ppp == test_set->labels[test]) {
         nof_success++;
      }

      if (test % 1000 == 0) {
         printf("test %5d\n", test);
      }
   }

//
// Summarize how many predictions matched the labels.
//
   printf("successful: %d / %d (%.2f%%)\n", nof_success, MNIST_TEST_COUNT, 100.0 * nof_success / MNIST_TEST_COUNT);

   genann_free(nn);
   free(test_set);
   return 0;
}
