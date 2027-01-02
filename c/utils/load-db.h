// vim: foldmethod=marker foldmarker={{{,}}}
//
// This MNIST loader was inspired by Nuri Park (https://github.com/projectgalateia/mnist)
// and slightly modified by René Nyffenegger.
//

#ifndef __MNIST_H__
#define __MNIST_H__

#ifdef __cplusplus
extern "C" {
#endif

#define MNIST_TRAIN_COUNT 60000
#define MNIST_TEST_COUNT  10000

// Width and height of an MNIST image in pixels.
#define MNIST_IMAGE_DIM 28

typedef struct {
   unsigned char pixel[MNIST_IMAGE_DIM][MNIST_IMAGE_DIM];
} mnist_image;

typedef struct { mnist_image images[MNIST_TRAIN_COUNT]; unsigned char labels[MNIST_TRAIN_COUNT]; } mnist_train;
typedef struct { mnist_image images[MNIST_TEST_COUNT ]; unsigned char labels[MNIST_TEST_COUNT ]; } mnist_test;

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static unsigned int read_big_endian_uint(FILE *file) { // {{{
// Read a four-byte big-endian unsigned integer.

   int i;
   unsigned int ret = 0;
   unsigned char v[4] = {0};

   fread(v, 1, sizeof(v), file);

   for (i = 0; i < 4; ++i) {
      ret <<= 8;
      ret |= v[i];
   }

   return ret;
} // }}}

static int mnist_load_from_db( // {{{
   const char    *db_path,
   const char    *set_name, // Must be "train" or "t10k"
   mnist_image   *images,
   unsigned char *labels,
   unsigned int   expected_count)
{

//
// Load one dataset into the two arrays of a dataset struct.
//
// Check comments for the return codes.
//
   int return_code = 0;
   unsigned int i;
   unsigned int image_cnt, label_cnt;
   unsigned int image_dim[2];

//
// Compose filenames from the dataset name ("train" or "t10k") and load them.
//
   char image_filename[4096];
   char label_filename[4096];

   snprintf(image_filename, sizeof(image_filename), "%s/%s-images-idx3-ubyte", db_path, set_name);
   snprintf(label_filename, sizeof(label_filename), "%s/%s-labels-idx1-ubyte", db_path, set_name);

   FILE *ifp = fopen(image_filename, "rb");
   FILE *lfp = fopen(label_filename, "rb");

   if (!ifp || !lfp) {
      return_code = -1; // No such files
      goto cleanup;
   }

//
// Perform some integrity tests {{{
// I am not sure if I want to keep them.
//
   if (read_big_endian_uint(ifp) != 2051) {
      return_code = -2; // Not a valid image file
      goto cleanup;
   }

   if (read_big_endian_uint(lfp) != 2049) {
      return_code = -3; // Not a valid label file
      goto cleanup;
   }

   image_cnt = read_big_endian_uint(ifp);

   label_cnt = read_big_endian_uint(lfp);

   if (image_cnt != label_cnt) {
      return_code = -4; // Element counts of 2 files mismatch
      goto cleanup;
   }

   for (i = 0; i < 2; ++i) {
      image_dim[i] = read_big_endian_uint(ifp);
   }

// Check both image dimensions against the expected size.
   if (image_dim[0] != MNIST_IMAGE_DIM || image_dim[1] != MNIST_IMAGE_DIM) {
      return_code = -2; // Not a valid image file
      goto cleanup;
   }

   if (image_cnt != expected_count) {
      return_code = -5; // Unexpected number of items
      goto cleanup;
   }

// }}}

// Read each stream in one go, matching the payload layout of the IDX files.
   if (fread(images, sizeof(mnist_image), image_cnt, ifp) != image_cnt ||
       fread(labels, 1, image_cnt, lfp) != image_cnt) {

      return_code = -7; // Unexpected end of file

      goto cleanup;
   }

cleanup:
   if (ifp) fclose(ifp);
   if (lfp) fclose(lfp);

   return return_code;
} // }}}

static const struct { // {{{ Known wrong labels in the MNIST training set: index and corrected label.

   unsigned int index;
   unsigned char label;
} mnist_label_corrections[] = {
   { 10994, 9 },
   { 32342, 4 },
   { 43454, 3 },
   { 59915, 7 }
}; // }}}

static mnist_train *mnist_load_train_(const char *db_path) { // {{{
//
// Allocate a dataset struct, read both streams into it, and return it,
// or NULL on error. The caller must release the struct with free().
//
   mnist_train *db = (mnist_train*) malloc(sizeof(mnist_train));

   if (!db) {
      return NULL;
   }

   if (mnist_load_from_db(
      db_path,
     "train",
      db->images,
      db->labels,
      MNIST_TRAIN_COUNT)) {
      free(db);
      return NULL;
   }

   return db;
} // }}}

mnist_train *mnist_load_train_ex(const char *db_path, bool correct_labels) { // {{{
//
// Load the training set and correct the four known wrong labels unless disabled.
//
   mnist_train *db = mnist_load_train_(db_path);
   if (!db || !correct_labels) {
      return db;
   }

   for (size_t i = 0; i < sizeof(mnist_label_corrections) / sizeof(mnist_label_corrections[0]); ++i) {
      db->labels[mnist_label_corrections[i].index] = mnist_label_corrections[i].label;
   }

   return db;
} // }}}

mnist_train *mnist_load_train(const char *db_path) { // {{{
//
// MNIST dataset loader with label corrections enabled by default.
//
   return mnist_load_train_ex(db_path, true);
} // }}}

mnist_test *mnist_load_test(const char *db_path) { // {{{
//
// Allocate only the requested dataset, so train and test use their exact size.
//
   mnist_test *db = (mnist_test*) malloc(sizeof(mnist_test));
   if (!db) {
      return NULL;
   }

   if (mnist_load_from_db(
      db_path,
     "t10k",
      db->images,
      db->labels,
      MNIST_TEST_COUNT)) {
      free(db);
      return NULL;
   }

   return db;
} // }}}

#ifdef __cplusplus
}
#endif

#endif
