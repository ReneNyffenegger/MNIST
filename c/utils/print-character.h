#ifndef __PRINT_CHARACTER_H__
#define __PRINT_CHARACTER_H__

#include <stdio.h>
#include "load-db.h"

static void print_character(const mnist_image *image) {
//
// Print a MNIST character using truecolor grayscale background.
//
   for (int row = 0; row < 28; ++row) {
      for (int col = 0; col < 28; ++col) {
         unsigned char v = image->pixel[row][col];
         printf("\033[48;2;%u;%u;%um  ", v, v, v);
      }
      printf("\033[0m\n");
   }
}

#endif /* __PRINT_CHARACTER_H__ */
