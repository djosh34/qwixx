#include "study.hpp"
#include <iostream>

namespace {
int errors = 0;
void check(bool ok, const char* message) {
    if (!ok) { ++errors; std::cerr << message << '\n'; }
}

void rules() {
    Sheet s{{4, 8, 10, 10}, {4, 3, 8, 7}, 2};
    check(s.score() == 70, "rulebook score");
    check(!s.legal({0, 3}) && !s.legal({0, 4}) && !s.legal({0, 11}), "no backfill or early lock");
    s.add({0, 5});
    int before = s.score();
    check(s.legal({0, 11}), "fifth cross enables lock");
    s.add({0, 11});
    check(s.score() == before + 13, "lock counts twice");
    Table t{3};
    check(t.share(0) == 1.0 / 3, "split ties");
    t.sheets[2].misses = 1;
    check(t.share(0) == 0.5 && !t.share(2), "no credit for trailing score");
    auto sums = choices(t, {}, {4,1,{2,2,6,6}}, true);
    check(sums.size == 4 && sums.marks[0].pos == 4 && sums.marks[3].pos == 8, "white directions");
    auto colors = choices(t, {}, {4,1,{2,2,6,6}}, false);
    check(colors.size == 8 && colors.marks[4].pos == 3 && colors.marks[5].pos == 6, "two whites per color");
}

void timing() {
    Player players[4]{{&styles[2]}, {&styles[2]}, {&styles[2]}, {&styles[2]}};
    Random noise{9};
    Table t{4};
    t.closed = 8;
    t.sheets[1] = t.sheets[2] = Sheet{{6}, {5}};
    t.sheets[3] = Sheet{{0,6}, {0,5}};
    t.sheets[0].last[2] = 4;
    check(turn(t, players, 0, {6,6,{1,1,1,1}}, noise), "end during white");
    check(t.closed == 11 && t.sheets[1].count[0] == 7 && t.sheets[2].count[0] == 7 &&
          t.sheets[3].count[1] == 7, "simultaneous shared lock and third lock");
    check(!t.sheets[0].misses && !t.sheets[0].score(), "no color or penalty after white end");
    t = Table{2};
    t.sheets[1] = Sheet{{6},{5}};
    t.sheets[0] = Sheet{{0,10,10,10}, {0,4,4,4}};
    check(!turn(t, players, 0, {6,6,{1,1,1,1}}, noise) && t.sheets[0].misses == 1,
          "die removed before color");
    t.sheets[0].misses = 3;
    check(turn(t, players, 0, {6,6,{1,1,1,1}}, noise) && t.sheets[0].misses == 4,
          "fourth penalty ends immediately");
    t = Table{2};
    t.sheets[0] = Sheet{{4},{4}};
    check(!turn(t, players, 0, {6,1,{6,2,3,4}}, noise) && t.sheets[0].count[0] == 7,
          "fifth on white, lock on color");
    check(!t.sheets[1].misses, "only the roller pays");
}

void decisions() {
    Memory mem;
    Table t{2};
    t.sheets[0] = Sheet{{4,3},{4,3}};
    for (const Policy& p : proposals()) {
        Decision d{p, t, 0, mem, {2,4,{4,6,1,1}}};
        Mark w = d.white(true);
        if (p.name == "reserve") check(w.row == 1 && w.pos == 5, "reserve red 6");
        if (p.name == "one") check(w.row == 0 && w.pos == 5, "flat one uses smallest gap");
        if (p.name == "guard") check(!d.fits(t.sheets[0], {0,6}), "do not skip six");
        if (p.name == "edges") check(d.fits({}, {0,4}) && !d.fits({}, {0,5}), "free edges");
        if (p.name == "gates") check(d.breaks_ladder({}, {0,7}) && !d.breaks_ladder({}, {0,6}), "five reachable");
    }
}
}

int main() {
    rules();
    timing();
    decisions();
    return errors != 0;
}
