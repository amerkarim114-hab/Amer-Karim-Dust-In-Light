import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.regex.Pattern;

public final class Dust {
    private static final long MODULUS = 1L << 32;
    private static final Pattern NUMBER = Pattern.compile("[+-]?(?:[0-9]+(?:\\.[0-9]*)?|\\.[0-9]+)(?:[eE][+-]?[0-9]+)?");

    private static double readNumber(String token) {
        if (!NUMBER.matcher(token).matches()) throw new NumberFormatException("INVALID_INPUT");
        return Double.parseDouble(token);
    }

    private static final class Generator {
        private long state;
        Generator(long seed) { state = seed; }
        double next() {
            state = (1664525 * state + 1013904223) & (MODULUS - 1);
            return (double) state / MODULUS;
        }
    }

    private static double wrap(double value) { return value - Math.floor(value); }
    private static double clampPointer(double value) { return Math.max(-.5, Math.min(.5, value)); }

    public static double[][] frame(double seed, double count, double seconds, double px, double py) {
        if (!(seed >= 0 && seed < MODULUS && Math.floor(seed) == seed &&
              count >= 1 && count <= 4096 && Math.floor(count) == count &&
              seconds >= 0 && seconds <= 86400 && Double.isFinite(px) && Double.isFinite(py)))
            throw new IllegalArgumentException("INVALID_INPUT");
        px = clampPointer(px);
        py = clampPointer(py);
        Generator random = new Generator((long) seed);
        double[][] result = new double[(int) count][4];
        for (double[] particle : result) {
            double originX = random.next(), originY = random.next();
            double radius = .4 + 1.8 * random.next();
            double rise = .0036 + .021 * random.next();
            double drift = (random.next() - .5) * .024;
            double opacity = .2 + .5 * random.next();
            double x = wrap(originX + drift * seconds), y = wrap(originY - rise * seconds);
            double twinkle = .6 + .4 * Math.sin(seconds + x * 9);
            particle[0] = x + px * .04 * radius;
            particle[1] = y + py * .04 * radius;
            particle[2] = radius;
            particle[3] = opacity * twinkle;
        }
        return result;
    }

    private static void runLine(String line) {
        if (line.isBlank()) return;
        try {
            String[] tokens = line.trim().split("\\s+");
            if (tokens.length != 5) throw new IllegalArgumentException("INVALID_INPUT");
            double[] p = new double[5];
            for (int i = 0; i < 5; ++i) p[i] = readNumber(tokens[i]);
            StringBuilder output = new StringBuilder("OK");
            for (double[] particle : frame(p[0], p[1], p[2], p[3], p[4]))
                for (double value : particle) output.append(' ').append(value);
            System.out.println(output);
        } catch (IllegalArgumentException error) {
            System.out.println("ERROR INVALID_INPUT");
        }
    }

    public static void main(String[] args) throws IOException {
        if (args.length > 0) {
            runLine(String.join(" ", args));
        } else {
            BufferedReader reader = new BufferedReader(new InputStreamReader(System.in));
            for (String line; (line = reader.readLine()) != null;) runLine(line);
        }
    }
}
