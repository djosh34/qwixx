#include "study.hpp"
#include <charconv>
#include <iostream>

namespace {
struct Moment {
    double sum = 0, squares = 0;
    void add(double x) { sum += x; squares += x * x; }
};

struct Batch {
    int size;
    int games;
    uint64_t seed;
    Random rng{seed};

    void emit(std::string_view pool, int error, Policy p, std::string_view versus,
              int count, Moment m) const {
        std::cout << seed << ',' << size << ',' << pool << ',' << error << ',' << name(p) << ','
                  << versus << ',' << count << ',' << m.sum << ',' << m.squares << '\n';
    }

    void compare(std::string_view pool, int error) {
        constexpr int n = std::size(field);
        Moment results[n][n]{};
        for (int k = 0; k < games; ++k) {
            Player others[4]{};
            for (int i = 0; i < size - 1; ++i) {
                if (pool == "field") others[i] = {field[rng.below(n)]};
                else if (pool == "mix") others[i] = {styles[rng.below(std::size(styles))], error};
                else for (Policy s : styles) if (name(s) == pool) others[i] = {s, error};
            }
            // Replay one table for every candidate. Each paired difference is a
            // single observation, not two independent results.
            uint64_t rolls = rng.next();
            double shares[n];
            for (int i = 0; i < n; ++i) {
                shares[i] = sample(size, field[i], others, rolls);
                results[i][i].add(shares[i]);
                for (int j = 0; j < i; ++j) results[i][j].add(shares[i] - shares[j]);
            }
        }
        for (int i = 0; i < n; ++i) for (int j = 0; j <= i; ++j)
            emit(pool, error, field[i], i == j ? "" : name(field[j]), games, results[i][j]);
    }

    void duels() {
        for (Policy a : field) for (Policy b : field) {
            if (a <= b) continue;
            Player opponent{b};
            Moment wins;
            for (int k = 0; k < games; ++k) wins.add(sample(2, a, &opponent, rng.next()));
            emit("duel", 0, a, name(b), games, wins);
        }
    }

    void slips(Policy p, Policy fallback) {
        int count = games / 10;
        Moment regular, slipped, delta;
        for (int k = 0; k < count; ++k) {
            Player others[4]{};
            for (int i = 0; i < size - 1; ++i) others[i] = {styles[rng.below(std::size(styles))], 5};
            uint64_t rolls = rng.next();
            double a = sample(size, p, others, rolls);
            double b = sample(size, p, others, rolls, true, fallback);
            regular.add(a);
            slipped.add(b);
            delta.add(b - a);
        }
        emit("normal", 5, p, "", count, regular);
        emit("slipped", 5, p, "", count, slipped);
        emit("change", 5, p, name(fallback), count, delta);
    }

    void run() {
        using enum Policy;
        for (int error : {0, 10}) {
            for (Policy style : styles) compare(name(style), error);
            compare("mix", error);
        }
        compare("field", 0);
        if (size == 2) duels();
        slips(Tall, Top);
        slips(Rescue, Tall);
        slips(Double, Rescue);
        slips(Chain, Double);
        slips(PairTop, Top);
        slips(Pairs, Tall);
        slips(Cap, Pairs);
    }
};

template<class T> bool parse(std::string_view arg, T& out) {
    auto end = arg.data() + arg.size();
    auto result = std::from_chars(arg.data(), end, out);
    return result.ec == std::errc{} && result.ptr == end;
}
}

int main(int argc, char** argv) {
    int size, games;
    uint64_t seed;
    if (argc != 4 || !parse(argv[1], size) || size < 2 || size > 5 ||
        !parse(argv[2], games) || games < 20 || !parse(argv[3], seed)) {
        std::cerr << "usage: study PLAYERS(2..5) GAMES_PER_CELL(>=20) SEED\n";
        return 1;
    }
    std::cout.precision(17);
    std::cout << "seed,players,pool,error,policy,versus,games,sum,squares\n";
    Batch{size, games, seed}.run();
    std::cout.flush();
    return !std::cout;
}
