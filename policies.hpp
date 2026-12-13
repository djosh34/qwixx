#pragma once

#include "model.hpp"
#include <algorithm>
#include <string>
#include <tuple>
#include <vector>

enum class Rule {
    Basic, Guard, Main, FixedMain, Read, ReadAlways, Rare, Fast, FixedFast,
    Reserve, Edges, Short, Ready, Fewest, Near, Reroute, Protect, First, Double, Chain, Ladder, Gates, Watch, Clock, Combined, Keepers, TwoOnly,
    Last, Hot, Closer
};
enum class Mode { Sequential, Rescue, Pairs };

struct Policy {
    std::string name;
    int gap = 1, opening = 1, late = 1;
    Rule rule = Rule::Basic;
    Mode mode = Mode::Sequential;
    bool sheet_order = false;
    int cap = 10;
};

inline std::vector<Policy> proposals() {
    using enum Rule;
    using enum Mode;
    return {
        {"edges",1,1,1,Edges,Pairs}, {"edgeSimple",1,1,1,Edges,Sequential,true},
        {"ladder",1,1,1,Ladder,Pairs}, {"gates",1,1,1,Gates,Pairs},
        {"watch",1,1,1,Watch,Pairs}, {"clock",0,0,2,Clock,Pairs},
        {"clockSimple",1,1,2,Edges,Pairs}, {"combined",0,0,2,Combined,Pairs},
        {"step",1,3,2}, {"guard",3,3,2,Guard}, {"guardSimple",10,10,0,Guard},
        {"main",1,3,2,Main}, {"fixedMain",1,3,2,FixedMain},
        {"read",1,3,3,Read}, {"stages",1,3,3,ReadAlways},
        {"box",1,3,1,Basic,Pairs}, {"boxSimple",1,3,1,Basic,Sequential,true},
        {"two",2,2,2,Basic,Pairs}, {"keepers",1,3,1,Keepers,Pairs},
        {"twoOnly",1,3,1,TwoOnly,Pairs}, {"last",1,3,3,Last,Pairs},
        {"hot",1,3,3,Hot,Pairs}, {"lap",1,3,3,Basic,Pairs},
        {"rare",1,1,1,Rare,Rescue}, {"fast",1,1,1,Fast,Rescue},
        {"fixedFast",1,1,1,FixedFast,Rescue}, {"reserve",1,1,1,Reserve,Rescue},
        {"one",1,1,1,Basic,Rescue}
    };
}

inline std::vector<Policy> openings() {
    using enum Rule;
    using enum Mode;
    std::vector<Policy> field;
    for (Mode mode : {Sequential, Rescue, Pairs}) {
        std::string prefix = mode == Pairs ? "pair" : (mode == Rescue ? "save" : "plain");
        for (int opening = 1; opening <= 5; ++opening) {
            for (int gap = 0; gap <= 2; ++gap) {
                if (gap > opening) continue;
                field.push_back({prefix + std::to_string(opening) + std::to_string(gap),
                                 gap, opening, gap, Basic, mode});
            }
        }
        for (int h = 0; h <= 2; ++h)
            field.push_back({prefix + "E" + std::to_string(h), h,h,h,Edges,mode});
        field.push_back({prefix + "T", 1,3,1,Basic,mode,true});
        field.push_back({prefix + "ET", 1,1,1,Edges,mode,true});
    }
    return field;
}

inline std::vector<Policy> refine() {
    using enum Rule;
    using enum Mode;
    std::vector<Policy> field;
    for (Mode mode : {Sequential, Rescue, Pairs}) {
        std::string prefix = mode == Pairs ? "P" : mode == Rescue ? "R" : "S";
        for (auto [name, rule] : {std::pair{"edges",Edges}, {"short",Short}, {"four",Ready},
                                  {"fresh",Fewest}, {"near",Near}, {"first",First}})
            field.push_back({prefix + name,1,1,1,rule,mode});
        for (int cap = 1; cap <= 4; ++cap)
            field.push_back({prefix + "cap" + std::to_string(cap),1,1,1,Edges,mode,false,cap});
        field.push_back({prefix + "tight",1,1,0,Edges,mode});
        field.push_back({prefix + "loose",1,1,2,Edges,mode});
        if (mode != Pairs) {
            field.push_back({prefix + "reroute",1,1,1,Reroute,mode});
            field.push_back({prefix + "protect",1,1,1,Protect,mode});
        }
    }
    return field;
}

inline std::vector<Policy> doubles() {
    using enum Rule;
    using enum Mode;
    std::vector<Policy> field;
    for (Mode mode : {Sequential, Rescue}) {
        std::string prefix = mode == Rescue ? "R" : "S";
        for (auto [name, rule] : {std::pair{"edges",Edges}, {"double",Double}, {"chain",Chain}}) {
            for (bool simple : {true,false}) {
                field.push_back({prefix + name + (simple ? "Top" : ""),1,1,1,rule,mode,simple});
                field.push_back({prefix + name + (simple ? "T3" : "3"),1,1,1,rule,mode,simple,3});
            }
        }
    }
    field.push_back({"pairs",1,1,1,Edges,Pairs});
    field.push_back({"pairs3",1,1,1,Edges,Pairs,false,3});
    return field;
}

struct Memory {
    int main[2]{-1,-1};
    int pace = 0;
    bool watch[4]{};
};

// A fresh view for each action. Only explicit table-reading rules inspect rivals.
struct Decision {
    const Policy& p;
    const Table& t;
    int seat;
    const Memory& memory;
    Roll dice;

    bool edges() const { return p.rule >= Rule::Edges && p.rule <= Rule::Combined; }
    bool gates() const { return p.rule == Rule::Gates || p.rule == Rule::Watch || p.rule == Rule::Combined; }
    bool keepers() const { return p.rule == Rule::Keepers || p.rule == Rule::TwoOnly; }
    bool main_rows() const { return p.rule == Rule::Main || p.rule == Rule::FixedMain; }

    void observe(Memory& mem, bool active) const {
        using enum Rule;
        bool read = p.rule == Read || p.rule == ReadAlways;
        if (!read && !(active && (p.rule == Clock || p.rule == Combined || p.rule == Watch))) return;
        int ready = 0, misses = 0;
        std::fill_n(mem.watch, 4, false);
        for (int i = 0; i < t.size; ++i) {
            misses = std::max(misses, t.sheets[i].misses);
            for (int r = 0; r < 4; ++r) {
                if (t.open(r) && t.sheets[i].count[r] >= 5) {
                    ++ready;
                    if (i != seat) mem.watch[r] = true;
                }
            }
        }
        if (read) mem.pace = misses >= 3 || t.closed ? 3 : (ready >= 2 || misses >= 2 ? 2 : 1);
        else mem.pace = misses >= 3 ? 2 : int(ready > 0);
    }

    bool main(int r) const {
        if (p.rule == Rule::Main) {
            int first = memory.main[r / 2];
            return first < 0 || first == r || !t.open(r ^ 1);
        }
        return r % 2 == 0 || (p.rule == Rule::Keepers && !t.open(r ^ 1));
    }
    int holes(const Sheet& s, Mark m) const {
        // Positions 3..9 are the numbers 4..10 in either direction.
        return std::max(0, std::min(9, m.pos - 1) - std::max(2, s.last[m.row]));
    }
    int gap(const Sheet& s, Mark m) const {
        return edges() ? holes(s, m) : m.pos - s.last[m.row] - 1;
    }
    bool breaks_ladder(const Sheet& s, Mark m) const {
        int n = s.count[m.row];
        return n < 5 && s.last[m.row] <= n + 5 && m.pos > n + 6;
    }
    bool take_lock(const Sheet& s, Mark m, bool white) const {
        using enum Rule;
        if (!t.closed || !(p.rule == Clock || p.rule == Combined || p.rule == Last || p.rule == Hot || p.rule == Read)) return true;
        Sheet after = s;
        after.add(m);
        bool winning = true;
        for (int i = 0; i < t.size; ++i) {
            if (i == seat) continue;
            const Sheet& other = t.sheets[i];
            if (white && p.rule != Read) {
                for (int r : {m.row, m.row ^ 1}) if (t.open(r) && other.count[r] >= 5) return true;
            }
            if (after.score() < other.score() + int(p.rule == Last || p.rule == Hot)) winning = false;
        }
        return winning;
    }
    bool fits(const Sheet& s, Mark m) const {
        using enum Rule;
        int r = m.row, n = s.count[r], g = gap(s, m);
        int limit = t.closed ? p.late : p.gap;
        switch (p.rule) {
        case Guard:
            return (t.closed && g <= p.late) || (g <= p.gap && (s.last[r] >= 7 || m.pos <= 5 || !g));
        case Main: case FixedMain:
            if (!main(r)) limit = 2;
            else if (p.rule == Main && !t.closed && n < 5 && m.pos - n - 1 > 3) return false;
            break;
        case Read: case ReadAlways: limit = memory.pace; break;
        case Rare: return holes(s, m) <= 1;
        case Fast: case FixedFast: {
            bool fast = r % 2 == 0;
            if (p.rule == Fast) fast = !t.open(r ^ 1) || s.last[r] + int(fast) > s.last[r ^ 1];
            return g <= (fast ? 3 : 1);
        }
        case Ladder: case Gates: case Watch: case Clock: case Combined:
            if (p.rule != Clock && m.pos > n + 6 && n < 5) return false;
            if (p.rule == Watch && memory.watch[r] && (n == 3 || n == 4)) limit = 2;
            if ((p.rule == Clock || p.rule == Combined) && !t.closed) limit = memory.pace;
            break;
        case Keepers: case TwoOnly:
            if (!main(r)) return p.rule == Keepers && g <= 3;
            break;
        case Hot:
            for (int i = 0; i < t.size; ++i) if (i != seat && t.sheets[i].count[r] >= 5) limit = 3;
            break;
        default: break;
        }
        return g <= (n ? limit : std::max(limit, p.opening));
    }

    using Rank = std::array<int, 7>; // Smaller wins. A pass sorts last.
    Rank rank(const Sheet& s, Mark m, bool rescue) const {
        if (!m.pos) return {2};
        int r = m.row, n = s.count[r];
        if (m.lock()) return {0, -n, r};
        int group = 0;
        if (main_rows() || keepers()) group = main(r) == rescue;
        if (p.rule == Rule::Closer && !rescue) group = -std::min(n, 4);
        if (p.rule == Rule::Fewest && !rescue) group = n;
        if (p.rule == Rule::First && !rescue) group = -n;
        if (rescue && gates() && breaks_ladder(s, m)) group = 1 + n;
        int height = p.sheet_order ? 0 : (rescue && p.mode != Mode::Rescue ? n : -n);
        if (p.rule == Rule::Short && !rescue) height = n;
        int tie = int(!rescue && (gates() || p.rule == Rule::Ready) && n != 4);
        if (p.rule == Rule::Near) tie = m.pos - s.last[r];
        return {1, group, gap(s, m), tie, height, r, m.pos};
    }

    Mark best(const Sheet& s, bool white, bool rescue = false, Mark protect = {}) const {
        Mark pick;
        Rank low{2};
        for (Mark m : choices(t, s, dice, white)) {
            if (m.lock()) {
                if (!take_lock(s, m, white)) continue;
            } else if (rescue) {
                if (s.misses < 3 && gap(s, m) > p.cap) continue;
                if (gates() && breaks_ladder(s, m) && s.misses < 2) continue;
                if (keepers() && main(m.row) && gap(s, m) > 3 && s.misses < 3) continue;
            } else {
                if (protect.pos && protect.row == m.row && m.pos >= protect.pos) continue;
                if (!fits(s, m)) continue;
            }
            Rank key = rank(s, m, rescue);
            if (key < low) { pick = m; low = key; }
        }
        return pick;
    }

    Mark rescue_white(const Sheet& s) const {
        Mark w = best(s, true, true), c = best(s, false, true);
        return rank(s, w, true) <= rank(s, c, true) ? w : Mark{};
    }
    Mark pair_white(const Sheet& s) const {
        auto key = [&](Mark w) {
            Sheet after = s;
            after.add(w);
            Mark c = best(after, false);
            int favored = keepers() ? int(w.pos && main(w.row)) + int(c.pos && main(c.row)) : 0;
            int total = (w.pos ? gap(s, w) : 0) + (c.pos ? gap(after, c) : 0);
            return std::tuple{!c.lock(), -int(w.pos != 0) - int(c.pos != 0), -favored, total,
                              rank(s, w, false), rank(after, c, false)};
        };
        Mark pick;
        auto low = key(pick);
        for (Mark w : choices(t, s, dice, true)) {
            if (w.lock() || !fits(s, w)) continue;
            auto trial = key(w);
            if (trial < low) { pick = w; low = trial; }
        }
        return std::get<1>(low) == 0 ? rescue_white(s) : pick;
    }
    Mark white(bool active) const {
        const Sheet& s = t.sheets[seat];
        Mark w = best(s, true);
        if (!active || w.lock()) return w;
        if (p.mode == Mode::Pairs) return pair_white(s);
        if (w.pos && (p.rule == Rule::Double || p.rule == Rule::Chain)) {
            Mark chain;
            for (Mark candidate : choices(t,s,dice,true)) {
                if (!fits(s,candidate)) continue;
                Sheet after = s;
                after.add(candidate);
                for (int x : {dice.a, dice.b}) {
                    int r = candidate.row, sum = x + dice.color[r];
                    Mark c{r, r < 2 ? sum - 1 : 13 - sum};
                    if (after.legal(c) && (c.lock() || fits(after,c)) && rank(s,candidate,false) < rank(s,chain,false)) chain = candidate;
                }
            }
            if (chain.pos) return chain;
            if (p.rule == Rule::Chain) {
                Mark c = best(s, false);
                Mark other = best(s, true, false, c);
                if (other.pos || (c.pos && (c.lock() || gap(s,c) < gap(s,w)))) return other;
            }
        }
        if (w.pos && (p.rule == Rule::Reroute || p.rule == Rule::Protect)) {
            Mark c = best(s, false);
            Mark other = best(s, true, false, c);
            if (other.pos || (p.rule == Rule::Protect && c.pos && (c.lock() || gap(s,c) < gap(s,w)))) return other;
        }
        if (p.mode == Mode::Rescue) {
            Mark c = best(s, false);
            if (!w.pos && !c.pos) return rescue_white(s);
            if (p.rule == Rule::Reserve) return best(s, true, false, c);
        }
        if (!w.pos && p.rule == Rule::Read && s.misses == 3 && !choices(t, s, dice, false).size) {
            for (Mark m : choices(t, s, dice, true)) if (m.lock()) return m;
        }
        return w;
    }
    Mark color(bool blank) const {
        const Sheet& s = t.sheets[seat];
        Mark c = best(s, false);
        if (!blank || c.pos) return c;
        c = best(s, false, true);
        if (!c.pos && p.rule == Rule::Read && s.misses == 3) {
            for (Mark m : choices(t, s, dice, false)) if (m.lock()) return m;
        }
        return c;
    }
};
