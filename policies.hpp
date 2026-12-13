#pragma once

#include "model.hpp"
#include <algorithm>
#include <string_view>
#include <tuple>

// The first ten are study entries. The last three are opponent assumptions.
enum class Policy { Flat, Open, Top, Tall, Rescue, Double, Chain, PairTop, Pairs, Cap,
                    Cautious, Closer, Eager };
inline constexpr Policy field[] = {Policy::Flat, Policy::Open, Policy::Top, Policy::Tall,
    Policy::Rescue, Policy::Double, Policy::Chain, Policy::PairTop, Policy::Pairs, Policy::Cap};
inline constexpr Policy styles[] = {Policy::Cautious, Policy::Closer, Policy::Eager};
inline constexpr std::string_view name(Policy p) {
    constexpr std::string_view names[] = {"flat", "open", "top", "tall", "rescue", "double",
        "chain", "pairTop", "pairs", "cap", "cautious", "closer", "eager"};
    return names[int(p)];
}

struct Decision {
    Policy p;
    const Table& table;
    Roll dice;

    bool cross_rescue() const {
        return p == Policy::Rescue || p == Policy::Double || p == Policy::Chain;
    }
    bool pairs() const {
        return p == Policy::PairTop || p == Policy::Pairs || p == Policy::Cap;
    }
    int cost(const Sheet& s, Mark m) const {
        if (!m.pos) return 0;
        int last = s.last[m.row];
        if (p == Policy::Flat || p == Policy::Open || p >= Policy::Cautious)
            return m.pos - last - 1;
        // Count only skipped 4..10, positions 3..9 in either direction.
        return std::max(0, std::min(9, m.pos - 1) - std::max(2, last));
    }
    bool fits(const Sheet& s, Mark m) const {
        if (m.lock() || p == Policy::Eager) return true;
        bool opening = !s.count[m.row];
        int limit = 1;
        if (p == Policy::Open && opening) limit = 3;
        if (p == Policy::Cautious && opening) limit = 2;
        if (p == Policy::Closer) limit = (opening || table.closed) ? 3 : 2;
        return cost(s, m) <= limit;
    }

    // Smaller sorts first. Pass is last. Position breaks ties within a row.
    using Rank = std::array<int, 6>;
    Rank rank(const Sheet& s, Mark m, bool forced = false) const {
        if (!m.pos) return {2};
        int n = s.count[m.row];
        if (m.lock()) return {0, -n, m.row};
        int priority = p == Policy::Closer && !forced ? -std::min(n, 4) : 0;
        bool by_row = p == Policy::Flat || p == Policy::Open || p == Policy::Top || p == Policy::PairTop;
        int height = by_row ? 0 : (forced && !cross_rescue() ? n : -n);
        return {1, priority, cost(s, m), height, m.row, m.pos};
    }
    Mark best(const Sheet& s, bool white, bool forced = false, Mark protect = {}) const {
        Mark pick;
        Rank low{2};
        for (Mark m : choices(table, s, dice, white)) {
            if (!forced && !fits(s, m)) continue;
            if (forced && p == Policy::Cap && s.misses < 3 && !m.lock() && cost(s, m) > 3) continue;
            if (!m.lock() && protect.pos && protect.row == m.row && m.pos >= protect.pos) continue;
            Rank key = rank(s, m, forced);
            if (key < low) { pick = m; low = key; }
        }
        return pick;
    }
    Mark rescue_white(const Sheet& s) const {
        Mark w = best(s, true, true), c = best(s, false, true);
        return rank(s, w, true) <= rank(s, c, true) ? w : Mark{};
    }
    Mark pair_white(const Sheet& s) const {
        // For each possible white (including pass), only its best color can win.
        auto key = [&](Mark w) {
            Sheet after = s;
            after.add(w);
            Mark c = best(after, false);
            int marks = int(w.pos != 0) + int(c.pos != 0);
            return std::tuple{!c.lock(), -marks, cost(s, w) + cost(after, c),
                              rank(s, w), rank(after, c)};
        };
        Mark pick;
        auto low = key(pick);
        for (Mark w : choices(table, s, dice, true)) {
            if (!fits(s, w)) continue;
            auto trial = key(w);
            if (trial < low) { pick = w; low = trial; }
        }
        return std::get<1>(low) == 0 ? rescue_white(s) : pick;
    }
    Mark same_row(const Sheet& s) const {
        Mark pick;
        for (Mark w : choices(table, s, dice, true)) {
            if (!fits(s, w)) continue;
            Sheet after = s;
            after.add(w);
            for (Mark c : choices(table, after, dice, false)) {
                if (w.row == c.row && fits(after, c) && rank(s, w) < rank(s, pick)) pick = w;
            }
        }
        return pick;
    }
    Mark white(const Sheet& s, bool active) const {
        Mark w = best(s, true);
        if (!active || w.lock()) return w;
        if (pairs()) return pair_white(s);
        if (!cross_rescue()) return w;
        if (!w.pos) return best(s, false).pos ? Mark{} : rescue_white(s);
        if (p == Policy::Rescue) return w;
        Mark twice = same_row(s);
        if (twice.pos) return twice;
        if (p == Policy::Chain) {
            Mark c = best(s, false);
            Mark other = best(s, true, false, c);
            if (other.pos || (c.pos && (c.lock() || cost(s, c) < cost(s, w)))) return other;
        }
        return w;
    }
    Mark color(const Sheet& s, bool blank) const {
        Mark c = best(s, false);
        return blank && !c.pos ? best(s, false, true) : c;
    }
};
