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
    Player players[4]{{Policy::Eager}, {Policy::Eager}, {Policy::Eager}, {Policy::Eager}};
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
    using enum Policy;
    Table t{2};
    Roll dice{3,3,{3,1,1,1}};
    Sheet s{{4,3},{4,3}};
    check(Decision{Chain,t,dice}.white(s, true).row == 1, "protect red 6");
    check(Decision{Chain,t,dice}.white(s, false).row == 0, "passive does not inspect colors");
    check(Decision{Pairs,t,dice}.white(s, true).row == 1, "two marks beat one");
    check(Decision{Rescue,t,dice}.white(s, true).row == 0, "choose white without planning pairs");
    Decision edge{Top,t,dice};
    check(edge.fits({}, {0,4}) && !edge.fits({}, {0,5}), "free edges");
    check(edge.cost(Sheet{{7}}, {0,10}) == 2, "count skipped nine and ten");
    check(edge.cost(Sheet{{8}}, {0,11}) == 1, "do not count eleven");
    check(!Decision{Flat,t,dice}.fits({}, {0,4}) && Decision{Open,t,dice}.fits({}, {0,4}), "opening exception");
    s = Sheet{{4,4},{2,4}};
    check(edge.white(s, false).row == 0 && Decision{Tall,t,dice}.white(s, false).row == 1, "height tie break");
    s = Sheet{{2,3},{2,3}};
    dice = {2,3,{4,1,1,1}};
    check(Decision{Double,t,dice}.white(s, true).row == 0 && Decision{Tall,t,dice}.white(s, true).row == 1,
          "red 5 allows red 6 even though yellow 5 costs less");
    s = Sheet{{0,0,10,10},{0,0,4,4}};
    dice = {4,4,{5,5,1,1}};
    check(Decision{Pairs,t,dice}.white(s, true).pos == 7, "rescue on white");
    check(!Decision{Cap,t,dice}.white(s, true).pos && !Decision{Cap,t,dice}.color(s,true).pos, "decline expensive rescue");
    s.misses = 3;
    check(Decision{Cap,t,dice}.white(s, true).pos == 7, "avoid fourth miss");
    Player others[2]{{Cautious,10},{Closer,10}};
    for (uint64_t seed = 0; seed < 100; ++seed)
        check(sample(3, Pairs, others, seed) == sample(3, Pairs, others, seed, true, Pairs), "paired streams");
}
}

int main() {
    rules();
    timing();
    decisions();
    return errors != 0;
}
