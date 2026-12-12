"""Sample deterministic dust particle positions from a seed and an elapsed time."""
import math
import re
import sys
from typing import NamedTuple

UINT32 = 2**32


class Mote(NamedTuple):
    x: float
    y: float
    radius: float
    rise: float
    drift: float
    opacity: float

NUMBER = re.compile(r'[+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?')

def read_number(token):
    if not NUMBER.fullmatch(token):
        raise ValueError('INVALID_INPUT')
    return float(token)



def random_stream(seed):
    state = seed
    while True:
        state = (1664525 * state + 1013904223) % UINT32
        yield state / UINT32


def wrap(value):
    return value - math.floor(value)


def frame(seed, count, seconds, pointer_x, pointer_y):
    if not (math.isfinite(seed) and seed == int(seed) and 0 <= seed < UINT32
            and math.isfinite(count) and count == int(count) and 1 <= count <= 4096
            and 0 <= seconds <= 86400 and math.isfinite(pointer_x) and math.isfinite(pointer_y)):
        raise ValueError('INVALID_INPUT')
    px = min(.5, max(-.5, pointer_x))
    py = min(.5, max(-.5, pointer_y))
    random = random_stream(int(seed))
    result = []
    for _ in range(int(count)):
        mote = Mote(next(random), next(random), .4 + 1.8 * next(random),
                    .0036 + .021 * next(random), (next(random) - .5) * .024,
                    .2 + .5 * next(random))
        x = wrap(mote.x + mote.drift * seconds)
        y = wrap(mote.y - mote.rise * seconds)
        twinkle = .6 + .4 * math.sin(seconds + x * 9)
        result.append((x + px * .04 * mote.radius, y + py * .04 * mote.radius,
                       mote.radius, mote.opacity * twinkle))
    return result


def run_line(line):
    try:
        tokens = line.split()
        if len(tokens) != 5:
            raise ValueError('INVALID_INPUT')
        result = frame(*(read_number(token) for token in tokens))
        return 'OK ' + ' '.join(format(value, '.15g') for mote in result for value in mote)
    except ValueError:
        return 'ERROR INVALID_INPUT'


if __name__ == '__main__':
    for row in ([' '.join(sys.argv[1:])] if len(sys.argv) > 1 else sys.stdin):
        if row.strip():
            print(run_line(row))
