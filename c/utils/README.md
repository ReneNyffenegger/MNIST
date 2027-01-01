[`load-db.h`](load-db.h) is based on [Nuri Park's MNIST loader](https://github.com/projectgalateia/mnist),
which is licensed under the [MIT License](https://github.com/projectgalateia/mnist/blob/master/LICENSE).
It has been modified for this project.

[`print-character.h`](print-character.h) provides `print_character()`,
which prints a 28 × 28 `mnist_image` to the terminal using truecolor
grayscale backgrounds. Each pixel is displayed as two spaces. The
terminal must support ANSI truecolor escape sequences.

## Examples

Refer to the programs in the [examples](examples/) directory. They can
be built by running `make` in that directory.
