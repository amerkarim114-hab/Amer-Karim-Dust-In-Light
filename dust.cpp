#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

namespace dust {
constexpr double modulus = 4294967296.0;

class Generator {
public:
    explicit Generator(std::uint32_t seed) : state_(seed) {}
    double next() {
        state_ = 1664525u * state_ + 1013904223u;
        return static_cast<double>(state_) / modulus;
    }
private:
    std::uint32_t state_;
};

struct Particle { double x, y, radius, opacity; };

double wrap(double value) { return value - std::floor(value); }

std::vector<Particle> frame(double seed, double count, double seconds, double px, double py) {
    if (!(seed >= 0 && seed < modulus && std::floor(seed) == seed &&
          count >= 1 && count <= 4096 && std::floor(count) == count &&
          seconds >= 0 && seconds <= 86400 && std::isfinite(px) && std::isfinite(py)))
        throw std::invalid_argument("INVALID_INPUT");
    Generator random(static_cast<std::uint32_t>(seed));
    px = std::clamp(px, -.5, .5);
    py = std::clamp(py, -.5, .5);
    std::vector<Particle> result;
    result.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < static_cast<int>(count); ++i) {
        const double originX = random.next(), originY = random.next();
        const double radius = .4 + 1.8 * random.next();
        const double rise = .0036 + .021 * random.next();
        const double drift = (random.next() - .5) * .024;
        const double opacity = .2 + .5 * random.next();
        const double x = wrap(originX + drift * seconds), y = wrap(originY - rise * seconds);
        const double twinkle = .6 + .4 * std::sin(seconds + x * 9);
        result.push_back({x + px * .04 * radius, y + py * .04 * radius, radius, opacity * twinkle});
    }
    return result;
}
}

void run_line(const std::string& line) {
    std::istringstream input(line);
    std::string token;
    std::vector<double> values;
    static const std::regex number(R"([+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?)");
    try {
        while (input >> token) {
            if (!std::regex_match(token, number)) throw std::invalid_argument("INVALID_INPUT");
            values.push_back(std::strtod(token.c_str(), nullptr));
        }
        if (values.empty()) return;
        if (values.size() != 5) throw std::invalid_argument("INVALID_INPUT");
        const auto particles = dust::frame(values[0], values[1], values[2], values[3], values[4]);
        std::cout << "OK" << std::setprecision(15);
        for (const auto& p : particles)
            std::cout << ' ' << p.x << ' ' << p.y << ' ' << p.radius << ' ' << p.opacity;
        std::cout << '\n';
    } catch (const std::exception&) {
        std::cout << "ERROR INVALID_INPUT\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        std::string line = argv[1];
        for (int i = 2; i < argc; ++i) line += std::string(" ") + argv[i];
        run_line(line);
    } else {
        for (std::string line; std::getline(std::cin, line);) run_line(line);
    }
}
