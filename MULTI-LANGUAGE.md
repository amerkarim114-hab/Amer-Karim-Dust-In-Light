# Amer Karim: dust-in-light

Usage: start a local server with `python3 -m http.server 8000 --bind 127.0.0.1`; then visit `http://127.0.0.1:8000/`. The matching CLI is `node cli.mjs`.

Inputs: seed (integer 0 through 4294967295), particle count (integer 1 through 4096), elapsed time (0 through 86400 seconds), and normalized pointer X and Y (clamped to -0.5 through +0.5). Each successful line starts with `OK`, then four columns per particle: normalized X, normalized Y, radius in CSS pixels, and opacity. Pointer offset may move particles outside the viewport. The first particle in this example is approximately `0.020528 0.044878 1.701763 0.091340`. These numbers drive the browser effect; this command does not open a window.

Use ASCII decimal numbers or scientific notation in the command line. You can also provide one case per line on standard input. Invalid input starts with `ERROR` and a stable error code instead of results.


## python

```sh
python3 dust.py 2027 2 4 0.25 -0.25
```

## cpp

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 dust.cpp -o dust
./dust 2027 2 4 0.25 -0.25
```

## java

```sh
java Dust.java 2027 2 4 0.25 -0.25
```

Run `python3 verify.py` from the repository root to execute the same fixtures across all four languages. It requires Python 3, Node.js 18+, g++ with C++17, and JDK 11+.
