#pragma once

#include "policies.hpp"

inline const Policy styles[] = {
    {"cautious", 0, 1, 1},
    {"closer", 2, 3, 3, Rule::Closer},
    {"eager", 10, 10, 10}
};

struct Player {
    const Policy* policy;
    int error = 0;
    Memory memory{};
};

// A mistake replaces this decision with a uniformly chosen legal mark or pass.
inline Mark mistake(const Options& moves, uint64_t seed) {
    int k = Random{seed}.below(moves.size + 1);
    return k == moves.size ? Mark{} : moves.marks[k];
}

inline bool turn(Table& t, Player players[], int roller, Roll dice, Random& noise) {
    Mark white[5];
    auto choose = [&](int i, bool first) {
        Player& player = players[i];
        Decision d{*player.policy, t, i, player.memory, dice};
        if (first) d.observe(player.memory, i == roller);
        uint64_t seed = noise.next();
        if (player.error && Random{seed}.below(100) < player.error)
            return mistake(choices(t, t.sheets[i], dice, first), seed ^ 1234567);
        return first ? d.white(i == roller) : d.color(!white[i].pos);
    };
    auto apply = [&](int i, Mark m) {
        t.apply(i, m);
        int& first = players[i].memory.main[m.row / 2];
        if (m.pos && first < 0) first = m.row;
    };
    for (int i = 0; i < t.size; ++i) white[i] = choose(i, true);
    for (int i = 0; i < t.size; ++i) apply(i, white[i]);
    if (t.ended()) return true;
    Mark color = choose(roller, false);
    apply(roller, color);
    if (!white[roller].pos && !color.pos) ++t.sheets[roller].misses;
    return t.ended() || t.sheets[roller].misses == 4;
}

inline double sample(int size, Player focal, const Player opponents[], uint64_t seed) {
    Random rng{seed};
    Random noise{rng.next()};
    int roller = rng.below(size);
    Table t{size};
    Player players[5]{focal};
    for (int i = 1; i < size; ++i) players[i] = opponents[i - 1];
    while (!turn(t, players, roller, rng.roll(), noise)) roller = (roller + 1) % size;
    return t.share(0);
}
