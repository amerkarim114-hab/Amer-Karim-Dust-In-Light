const UINT32 = 2 ** 32;
const MAX_SEED = UINT32 - 1;
const clamp = (value, min, max) => Math.min(max, Math.max(min, value));
const wrap = value => value - Math.floor(value);
const valid = (value, min, max) => Number.isFinite(value) && value >= min && value <= max;

function generator(seed) {
  let state = seed >>> 0;
  return () => {
    // Math.imul keeps multiplication exact modulo 2^32.
    state = (Math.imul(1664525, state) + 1013904223) >>> 0;
    return state / UINT32;
  };
}

export function makeMotes(seed, count) {
  if (!Number.isInteger(seed) || !valid(seed, 0, MAX_SEED) ||
      !Number.isInteger(count) || !valid(count, 1, 4096)) throw new RangeError('INVALID_INPUT');
  const random = generator(seed);
  return Array.from({ length: count }, () => ({
    x: random(), y: random(), radius: .4 + 1.8 * random(),
    rise: .0036 + .021 * random(), drift: (random() - .5) * .024,
    opacity: .2 + .5 * random(),
  }));
}

export function sample(mote, seconds, pointerX = 0, pointerY = 0) {
  const x = wrap(mote.x + mote.drift * seconds);
  const y = wrap(mote.y - mote.rise * seconds);
  const twinkle = .6 + .4 * Math.sin(seconds + x * 9);
  return [x + clamp(pointerX, -.5, .5) * .04 * mote.radius,
    y + clamp(pointerY, -.5, .5) * .04 * mote.radius, mote.radius, mote.opacity * twinkle];
}

export function frame(seed, count, seconds, pointerX = 0, pointerY = 0) {
  if (!valid(seconds, 0, 86400) || !Number.isFinite(pointerX) || !Number.isFinite(pointerY)) {
    throw new RangeError('INVALID_INPUT');
  }
  return makeMotes(seed, count).map(mote => sample(mote, seconds, pointerX, pointerY));
}
