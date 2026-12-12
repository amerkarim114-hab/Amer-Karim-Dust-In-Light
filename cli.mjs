import { createInterface } from 'node:readline';
import { frame } from './core.mjs';

const args = process.argv.slice(2);
const numeric = /^[+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?$/;
const readNumber = token => numeric.test(token) ? Number(token) : NaN;
const lines = args.length ? [args.join(' ')] : createInterface({ input: process.stdin });
for await (const line of lines) {
  if (!line.trim()) continue;
  const params = line.trim().split(/\s+/).map(readNumber);
  try {
    if (params.length !== 5) throw new RangeError('INVALID_INPUT');
    console.log(`OK ${frame(...params).map(mote => mote.join(' ')).join(' ')}`);
  } catch (error) {
    console.log('ERROR', error.message);
  }
}
