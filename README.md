# The gunzipped MNIST database of handwritten digits and related stuff

MNIST is a database of handwritten digits consisting of a training set of
60,000 examples and a test set of 10,000 examples.

In this repo, the database is stored in the [`db`](db) directory. The
original files are usually gzip-compressed; here they are gunzipped.

- `train-images-idx3-ubyte`: training set images
- `train-labels-idx1-ubyte`: training set labels
- `t10k-images-idx3-ubyte`: test set images
- `t10k-labels-idx1-ubyte`: test set labels

The first 5,000 examples of the test set are taken from the original NIST
training set. The last 5,000 are taken from the original NIST test set.
The first 5,000 are cleaner and easier than the last 5,000.

The original MNIST training set contains at least four incorrect labels, at
indices 59915, 32342, 43454 and 10994. See the
[IEEE paper](https://ieeexplore.ieee.org/document/8851920) and
[Reddit discussion](https://www.reddit.com/r/mlscaling/comments/1ebnmgv/errors_in_mnist/?solution=286707f5b794a55c286707f5b794a55c&js_challenge=1&jsc_token=2824be10929bdc604753c70a67a1c33126594f77a99e807d9565a5c8074dafff&jsc_orig_r=).
The `correct_labels` parameter of `mnist_load_train_ex` specifies whether
these four labels are corrected.

## c/utils

[`c/utils`](c/utils) provides a few C helper functions in relation to the
MNIST database.

[`c/utils/load-db.h`](c/utils/load-db.h) provides these loading functions:
- `mnist_load_train(db_path)` loads the training set and corrects four known
  incorrect labels.
- `mnist_load_train_ex(db_path, correct_labels)` loads the training set with
  label correction enabled or disabled.
- `mnist_load_test(db_path)` loads the test set.

Each function returns `NULL` on failure. The caller must release a
successfully returned `db` with `free(db)`.

See also the [`README.md`](c/utils/README.md) in this directory.

## c/genann

The [`c/genann`](c/genann/) uses the [genann](https://github.com/codeplea/genann) library
to train the recognition of the digits. See the corresponding [`README.md`](c/genann/README.md)
for more information.
