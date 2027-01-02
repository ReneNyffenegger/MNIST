#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <unistd.h>

#include "genann.h"
#include "byte-to-double.h"

static int parseInteger(const char *text, int minimum, int *value) {
//
// Parse an integer option without accepting trailing text or overflow.
//
   char *end;
   errno = 0;
   long parsed = strtol(text, &end, 10);
   if (errno || end == text || *end || parsed < minimum || parsed > INT_MAX) {
      return 0;
   }

  *value = (int) parsed;
   return 1;
}

static int parseOptions(int argc, char **argv, int *epochs, int *hiddenLayers, int *hidden) {
//
// Parse and validate the training options.
//
   int option;

   while ((option = getopt(argc, argv, "e:l:n:")) != -1) {
      int valid = 0;
      switch (option) {
         case 'e': valid = parseInteger(optarg, 1, epochs);       break;
         case 'l': valid = parseInteger(optarg, 0, hiddenLayers); break;
         case 'n': valid = parseInteger(optarg, 1, hidden);       break;
      }
      if (!valid) {
         fprintf(stderr, "Usage: %s [-e epochs] [-l hidden-layers] [-n neurons]\n", argv[0]);
         return 0;
      }
   }
   if (optind != argc) {
      fprintf(stderr, "Usage: %s [-e epochs] [-l hidden-layers] [-n neurons]\n", argv[0]);
      return 0;
   }
   return 1;
}

static int saveModel(const genann *nn, int epochs, int hiddenLayers, int hidden) {
//
// Include the effective training settings in the saved model name.
//
   char filename[100];
   snprintf(filename, sizeof(filename), "mnist-e%d-l%d-n%d.ann", epochs, hiddenLayers, hidden);
   FILE *fp = fopen(filename, "w");
   if (!fp) {
      fprintf(stderr, "Could not open %s for writing\n", filename);
      return 0;
   }
   genann_write(nn, fp);
   fclose(fp);
   printf("Saved %s\n", filename);
   return 1;
}

int main(int argc, char **argv) {
//
// Read the training settings, retaining the original defaults.
//
   int epochs       = 1;
   int hiddenLayers = 2;
   int hidden       = MNIST_IMAGE_DIM * MNIST_IMAGE_DIM;

   if (!parseOptions(argc, argv, &epochs, &hiddenLayers, &hidden)) {
      return 1;
   }

   printf("Epochs: %d, hidden layers: %d, neurons per layer: %d\n", epochs, hiddenLayers, hidden);

   srand(2808);

   mnist_train *training_set = mnist_load_train("../../db");

   if (!training_set) {
      printf("Could not load training set\n");
      return 1;
   }
   printf("count training set: %d\n", MNIST_TRAIN_COUNT);
//
// Use the MNIST image dimensions for the network and input buffer.
//
   genann *nn = genann_init(
      MNIST_IMAGE_DIM * MNIST_IMAGE_DIM,  // inputs
      hiddenLayers                     ,  // hidden_layers
      hidden                           ,  // hidden
      10                                  // outputs
   );

   if (!nn) {
      fprintf(stderr, "Could not create network\n");
      free(training_set);
      return 1;
   }

   double inputs[MNIST_IMAGE_DIM * MNIST_IMAGE_DIM];
   double desired_outputs[10];

   int indices[MNIST_TRAIN_COUNT];
   for (int i = 0; i < MNIST_TRAIN_COUNT; i++) {
      indices[i] = i;
   }

   for (int epoch = 0; epoch < epochs; epoch++) {
   
      for (int i = MNIST_TRAIN_COUNT - 1; i > 0; i--) {
      //
      // Shuffle indices for each epoch without moving the image data.
      //
         int j = rand() % (i + 1);
         int tmp = indices[i];
         indices[i] = indices[j];
         indices[j] = tmp;
      }
    
      printf("Epoch %d / %d\n", epoch + 1, epochs);
      for (int train = 0; train < MNIST_TRAIN_COUNT; train++) {
         int index = indices[train];
         image_to_doubles(&training_set->images[index], inputs);

         #ifdef __STDC_IEC_559__
            memset(desired_outputs, 0, sizeof(desired_outputs));
         #else
         //
         // https://stackoverflow.com/a/4630036/180275
         //
            #error "expected __STDC_IEC_559__ not defined"
         #endif

         desired_outputs[training_set->labels[index]] = 1.0;
         genann_train(nn, inputs, desired_outputs, 0.05);

         if (train % 1000 == 0) {
            printf("  Train %5d\n", train);
         }
      }
   }

   int saved = saveModel(nn, epochs, hiddenLayers, hidden);

   genann_free(nn);
   free(training_set);
   return saved ? 0 : 1;
}
