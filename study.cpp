#include "study.hpp"
#include <charconv>
#include <iostream>
#include <string_view>

namespace {
struct Moment {
    double sum = 0, squares = 0;
    void add(double x) { sum += x; squares += x * x; }
};

void compare(const std::vector<Policy>& field, int size, int games, Random& rng,
             std::string_view pool, int error, bool paired) {
    int n = int(field.size());
    std::vector<double> shares(n);
    std::vector<Moment> results(n * n);
    for (int k = 0; k < games; ++k) {
        Player others[4]{};
        for (int i = 0; i < size - 1; ++i) {
            if (pool == "field") others[i] = {&field[rng.below(n)]};
            else if (pool == "mix") others[i] = {&styles[rng.below(3)], error};
            else for (const Policy& s : styles) if (s.name == pool) others[i] = {&s, error};
        }
        uint64_t seed = rng.next();
        for (int i = 0; i < n; ++i) {
            shares[i] = sample(size, {&field[i]}, others, seed);
            results[i*n+i].add(shares[i]);
            if (paired) for (int j = 0; j < i; ++j) results[i*n+j].add(shares[i] - shares[j]);
        }
    }
    for (int i = 0; i < n; ++i) {
        for (int j = paired ? 0 : i; j <= i; ++j) {
            const auto& m = results[i*n+j];
            std::cout << size << ',' << pool << ',' << error << ',' << field[i].name << ','
                      << (i == j ? "" : field[j].name) << ',' << games << ',' << m.sum << ',' << m.squares << '\n';
        }
    }
}

template<class T> bool parse(std::string_view arg, T& out) {
    auto end = arg.data() + arg.size();
    auto result = std::from_chars(arg.data(), end, out);
    return result.ec == std::errc{} && result.ptr == end;
}
}

int main(int argc, char** argv) {
    int games;
    uint64_t seed;
    if ((argc != 3 && argc != 4) || !parse(argv[1], games) || games < 2 || !parse(argv[2], seed)) {
        std::cerr << "usage: study GAMES_PER_CELL SEED [openings|refine|doubles]\n";
        return 1;
    }
    Random rng{seed};
    std::cout.precision(16);
    std::cout << "players,pool,error,policy,versus,games,sum,squares\n";
    std::string_view stage = argc == 4 ? argv[3] : "ideas";
    auto field = stage == "doubles" ? doubles() : stage == "refine" ? refine() : stage == "openings" ? openings() : proposals();
    for (int size = 2; size <= 5; ++size) {
        compare(field, size, games, rng, "mix", 5, false);
        compare(field, size, games, rng, "field", 0, false);
    }
    std::cout.flush();
    return !std::cout;
}
