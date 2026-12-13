#pragma once

#include "policies.hpp"

struct Player {
    Policy policy;
    int error = 0;
};

// A mistake replaces this decision with a uniformly chosen legal mark or pass.
inline Mark mistake(const Options& moves, uint64_t seed) {
    int k = Random{seed}.below(moves.size + 1);
    return k == moves.size ? Mark{} : moves.marks[k];
}

inline bool turn(Table& t, const Player players[], int roller, Roll dice, Random& noise) {
    Mark white[5];
    auto choose = [&](int i, bool first) {
        const Sheet& s = t.sheets[i];
        Decision d{players[i].policy, t, dice};
        Random draw{noise.next()};
        if (players[i].error && draw.below(100) < players[i].error)
            return mistake(choices(t, s, dice, first), draw.state);
        return first ? d.white(s, i == roller) : d.color(s, !white[i].pos);
    };
    // All white choices read the same pre-roll state. Co-locks count for each
    // eligible player, but a color is removed only once.
    for (int i = 0; i < t.size; ++i) white[i] = choose(i, true);
    for (int i = 0; i < t.size; ++i) t.apply(i, white[i]);
    if (t.ended()) return true;
    Mark color = choose(roller, false);
    t.apply(roller, color);
    if (!white[roller].pos && !color.pos) ++t.sheets[roller].misses;
    return t.ended() || t.sheets[roller].misses == 4;
}

inline double sample(int size, Policy focal, const Player opponents[], uint64_t seed,
                     bool slips = false, Policy fallback = Policy::Top) {
    Random rng{seed};
    Random noise{rng.next()};
    Random forget{seed ^ 0x4ab0134971dfd82eULL};
    int roller = rng.below(size);
    Table t{size};
    Player players[5]{};
    for (int i = 1; i < size; ++i) players[i] = opponents[i - 1];
    do {
        players[0].policy = slips && forget.below(100) < 5 ? fallback : focal;
        if (turn(t, players, roller, rng.roll(), noise)) return t.share(0);
        roller = (roller + 1) % size;
    } while (true);
}
