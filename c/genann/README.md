> [!CAUTION]
> This repo is obsoleted, scheduled for deletion, and
> being replaced by [MNIST -> c/genann](https://github.com/ReneNyffenegger/MNIST/tree/master/c/genann).


# Traning a Neural Network on MNIST with genann

[genann](https://github.com/codeplea/genann) is a simple neural nerwork library in C99 written by
[Lewis van Winkle](https://github.com/codeplea/genann/blob/master/CITATION.cff) and
licenced under the [zlib License](https://github.com/codeplea/genann/blob/master/LICENSE).

The source files [`genann.h`](genann.h) and [`genann.c`](genann.c) correspond to the gennan's repository's
[commit d5937a3](https://github.com/codeplea/genann/commits/master/) (Version 1.2.0, 2026-12-30).

## Training and testing

The [`Makefile`](Makefile) builds two targets: `train` and `test` by simply invoking `make`.

The MNIST database is assumed to be in [`../../db`](../../db).

```sh
make
./train -e 10 -l 1 -n 256
./test mnist-e10-l1-n256.ann
```

**Parameters for `train`**
- `-e` sets the number of epochs (default 1)
- `-l` the number of hidden layers (default 2), and
- `-n` the neurons per hidden layer (default 784).

Training shuffles the examples each epoch with a fixed random seed. The model
filename records the effective settings, including defaults.

**Parameters for `test`**:\
`test` requires the model filename as its argument.
