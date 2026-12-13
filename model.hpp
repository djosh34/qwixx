#pragma once

#include <array>
#include <bit>
#include <cstdint>

// Positions 1..11 run left to right in either direction. Zero denotes a pass.
struct Mark {
    int row = 0;
    int pos = 0;
    bool lock() const { return pos == 11; }
};

struct Sheet {
    int last[4]{};
    int count[4]{}; // Includes lock crosses.
    int misses = 0;

    bool legal(Mark m) const {
        return m.pos > last[m.row] && (!m.lock() || count[m.row] >= 5);
    }
    void add(Mark m) {
        if (m.pos) {
            last[m.row] = m.pos;
            count[m.row] += 1 + m.lock();
        }
    }
    int score() const {
        int total = -5 * misses;
        for (int n : count) total += n * (n + 1) / 2;
        return total;
    }
};

struct Table {
    int size;
    Sheet sheets[5]{};
    unsigned closed = 0;

    bool open(int r) const { return !(closed & (1u << r)); }
    bool ended() const { return std::popcount(closed) >= 2; }
    void apply(int seat, Mark m) {
        sheets[seat].add(m);
        if (m.lock()) closed |= 1u << m.row;
    }
    double share(int seat) const {
        int score = sheets[seat].score(), ties = 1;
        for (int i = 0; i < size; ++i) {
            if (i == seat) continue;
            int other = sheets[i].score();
            if (other > score) return 0;
            ties += other == score;
        }
        return 1.0 / ties;
    }
};

struct Roll {
    int a, b;
    int color[4];
};

struct Options {
    Mark marks[8];
    int size = 0;
    const Mark* begin() const { return marks; }
    const Mark* end() const { return marks + size; }
};

inline Options choices(const Table& t, const Sheet& s, Roll dice, bool white) {
    Options out;
    for (int r = 0; r < 4; ++r) {
        if (!t.open(r)) continue;
        auto offer = [&](int sum) {
            Mark m{r, r < 2 ? sum - 1 : 13 - sum};
            if (s.legal(m)) out.marks[out.size++] = m;
        };
        if (white) offer(dice.a + dice.b);
        else {
            offer(dice.a + dice.color[r]);
            if (dice.b != dice.a) offer(dice.b + dice.color[r]);
        }
    }
    return out;
}

// SplitMix64. Draws for a turn never depend on which marks were chosen.
struct Random {
    uint64_t state;
    uint64_t next() {
        uint64_t z = (state += 0x9e3779b97f4a7c15ULL);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        return z ^ (z >> 31);
    }
    int below(unsigned n) {
        uint64_t x;
        do x = next(); while (x < -uint64_t(n) % n);
        return int(x % n);
    }
    int die() { return below(6) + 1; }
    Roll roll() { return {die(), die(), {die(), die(), die(), die()}}; }
};
