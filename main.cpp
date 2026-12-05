#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>
#include <iomanip>
using namespace std;

// Four required constants
const int TOTAL_RUNS = 10000;
const int AARON_ODDS = 33;      // 1/3 ≈ 33%
const int BOB_ODDS   = 50;      // 1/2 = 50%
const int CHARLIE_ODDS = 100;   // never misses

// Prototypes
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);
void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);
int simulate_duel_strategy1();
int simulate_duel_strategy2();
void test_at_least_two_alive(void);
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

int main()
{
    cout << "*** Welcome to Group 14's Duel Simulator ***\n\n";
    srand(time(0));

    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    // Strategy 1 simulation
    cout << "Ready to test strategy 1 (run " << TOTAL_RUNS << " times):\n";
    int aaron_wins1 = 0, bob_wins1 = 0, charlie_wins1 = 0;
    for (int i = 0; i < TOTAL_RUNS; i++) {
        int w = simulate_duel_strategy1();
        if (w == 0) aaron_wins1++;
        else if (w == 1) bob_wins1++;
        else charlie_wins1++;
    }
    cout << fixed << setprecision(2);
    cout << "Aaron won "   << aaron_wins1   << "/" << TOTAL_RUNS << " duels or "
         << (100.0*aaron_wins1/TOTAL_RUNS)   << "%\n";
    cout << "Bob won "     << bob_wins1     << "/" << TOTAL_RUNS << " duels or "
         << (100.0*bob_wins1/TOTAL_RUNS)     << "%\n";
    cout << "Charlie won " << charlie_wins1 << "/" << TOTAL_RUNS << " duels or "
         << (100.0*charlie_wins1/TOTAL_RUNS) << "%\n\n";

    // Strategy 2 simulation
    cout << "Ready to test strategy 2 (run " << TOTAL_RUNS << " times):\n";
    int aaron_wins2 = 0, bob_wins2 = 0, charlie_wins2 = 0;
    for (int i = 0; i < TOTAL_RUNS; i++) {
        int w = simulate_duel_strategy2();
        if (w == 0) aaron_wins2++;
        else if (w == 1) bob_wins2++;
        else charlie_wins2++;
    }
    cout << "Aaron won "   << aaron_wins2   << "/" << TOTAL_RUNS << " duels or "
         << (100.0*aaron_wins2/TOTAL_RUNS)   << "%\n";
    cout << "Bob won "     << bob_wins2     << "/" << TOTAL_RUNS << " duels or "
         << (100.0*bob_wins2/TOTAL_RUNS)     << "%\n";
    cout << "Charlie won " << charlie_wins2 << "/" << TOTAL_RUNS << " duels or "
         << (100.0*charlie_wins2/TOTAL_RUNS) << "%\n\n";

    if (aaron_wins2 > aaron_wins1)
        cout << "Strategy 2 is better than strategy 1.\n";
    else
        cout << "Strategy 1 is better than strategy 2.\n";

    return 0;
}

// ─── Core function implementations ───────────────────────────────────────────

bool at_least_two_alive(bool a, bool b, bool c) {
    return (a + b + c) >= 2;
}

void Aaron_shoots1(bool& B_alive, bool& C_alive) {
    // Strategy 1: shoot the most accurate shooter still alive
    if (C_alive) {
        cout << "Aaron is shooting at Charlie\n";
        if (rand() % 100 < AARON_ODDS) { C_alive = false; cout << "Charlie is dead.\n"; }
        else cout << "Aaron misses.\n";
    } else if (B_alive) {
        cout << "Aaron is shooting at Bob\n";
        if (rand() % 100 < AARON_ODDS) { B_alive = false; cout << "Bob is dead.\n"; }
        else cout << "Aaron misses.\n";
    }
}

void Bob_shoots(bool& A_alive, bool& C_alive) {
    if (C_alive) {
        cout << "Bob is shooting at Charlie\n";
        if (rand() % 100 < BOB_ODDS) { C_alive = false; cout << "Charlie is dead.\n"; }
        else cout << "Bob missed.\n";
    } else if (A_alive) {
        cout << "Bob is shooting at Aaron\n";
        if (rand() % 100 < BOB_ODDS) { A_alive = false; cout << "Aaron is dead.\n"; }
        else cout << "Bob missed.\n";
    }
}

void Charlie_shoots(bool& A_alive, bool& B_alive) {
    // Charlie never misses; targets the more accurate of the two alive
    if (B_alive) { B_alive = false; cout << "Charlie is shooting at Bob\nBob is dead.\n"; }
    else if (A_alive) { A_alive = false; cout << "Charlie is shooting at Aaron\nAaron is dead.\n"; }
}

void Aaron_shoots2(bool& B_alive, bool& C_alive) {
    // Strategy 2: intentionally miss on first shot (both alive), then shoot normally
    if (B_alive && C_alive) {
        cout << "Aaron intentionally misses his first shot\n";
        cout << "Both Bob and Charlie are alive.\n";
        return; // do nothing
    }
    if (C_alive) {
        cout << "Aaron is shooting at Charlie\n";
        if (rand() % 100 < AARON_ODDS) { C_alive = false; cout << "Charlie is dead.\n"; }
        else cout << "Aaron misses.\n";
    } else if (B_alive) {
        cout << "Aaron is shooting at Bob\n";
        if (rand() % 100 < AARON_ODDS) { B_alive = false; cout << "Bob is dead.\n"; }
        else cout << "Aaron misses.\n";
    }
}

// ─── Duel simulators ─────────────────────────────────────────────────────────

int simulate_duel_strategy1() {
    bool A = true, B = true, C = true;
    while (at_least_two_alive(A, B, C)) {
        if (A) {
            if (C) { int r = rand()%100; if (r < AARON_ODDS) C = false; }
            else if (B) { int r = rand()%100; if (r < AARON_ODDS) B = false; }
        }
        if (B) {
            if (C) { int r = rand()%100; if (r < BOB_ODDS) C = false; }
            else if (A) { int r = rand()%100; if (r < BOB_ODDS) A = false; }
        }
        if (C) {
            if (B) B = false;
            else if (A) A = false;
        }
    }
    if (A) return 0; if (B) return 1; return 2;
}

int simulate_duel_strategy2() {
    bool A = true, B = true, C = true;
    bool first_shot = true;
    while (at_least_two_alive(A, B, C)) {
        if (A) {
            if (first_shot && B && C) {
                // intentionally miss
            } else {
                if (C) { int r = rand()%100; if (r < AARON_ODDS) C = false; }
                else if (B) { int r = rand()%100; if (r < AARON_ODDS) B = false; }
            }
            first_shot = false;
        }
        if (B) {
            if (C) { int r = rand()%100; if (r < BOB_ODDS) C = false; }
            else if (A) { int r = rand()%100; if (r < BOB_ODDS) A = false; }
        }
        if (C) {
            if (B) B = false;
            else if (A) A = false;
        }
    }
    if (A) return 0; if (B) return 1; return 2;
}

// ─── Unit test drivers ───────────────────────────────────────────────────────

void test_at_least_two_alive(void) {
    cout << "Unit Testing 1: Function – at_least_two_alive()\n";
    cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(true, true, true));
    cout << "Case passed ...\n";
    cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(false, true, true));
    cout << "Case passed ...\n";
    cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(true == at_least_two_alive(true, false, true));
    cout << "Case passed ...\n";
    cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(true == at_least_two_alive(true, true, false));
    cout << "Case passed ...\n";
    cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(false == at_least_two_alive(false, false, true));
    cout << "Case passed ...\n";
    cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(false == at_least_two_alive(false, true, false));
    cout << "Case passed ...\n";
    cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(true, false, false));
    cout << "Case passed ...\n";
    cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(false, false, false));
    cout << "Case passed ...\n\n";
}

void test_Aaron_shoots1(void) {
    cout << "Unit Testing 2: Function Aaron_shoots1(Bob_alive, Charlie_alive)\n";
    // Case 1: both alive → Aaron shoots Charlie (probabilistic, just verify no crash & Bob unchanged)
    bool B1 = true, C1 = true;
    cout << "Case 1: Bob alive, Charlie alive\n";
    for (int i = 0; i < 50; i++) { B1 = true; C1 = true; Aaron_shoots1(B1, C1); }
    assert(B1 == true); // Aaron never targets Bob while Charlie alive
    cout << "Case passed ...\n";
    // Case 2: Bob dead, Charlie alive
    bool B2 = false, C2 = true;
    cout << "Case 2: Bob dead, Charlie alive\n";
    for (int i = 0; i < 50; i++) { B2 = false; C2 = true; Aaron_shoots1(B2, C2); }
    assert(B2 == false);
    cout << "Case passed ...\n";
    // Case 3: Bob alive, Charlie dead
    bool B3 = true, C3 = false;
    cout << "Case 3: Bob alive, Charlie dead\n";
    for (int i = 0; i < 50; i++) { B3 = true; C3 = false; Aaron_shoots1(B3, C3); }
    assert(C3 == false);
    cout << "Case passed ...\n\n";
}

void test_Bob_shoots(void) {
    cout << "Unit Testing 3: Function Bob_shoots(Aaron_alive, Charlie_alive)\n";
    bool A1 = true, C1 = true;
    cout << "Case 1: Aaron alive, Charlie alive\n";
    for (int i = 0; i < 50; i++) { A1 = true; C1 = true; Bob_shoots(A1, C1); }
    assert(A1 == true); // Bob never targets Aaron while Charlie alive
    cout << "Case passed ...\n";
    bool A2 = false, C2 = true;
    cout << "Case 2: Aaron dead, Charlie alive\n";
    for (int i = 0; i < 50; i++) { A2 = false; C2 = true; Bob_shoots(A2, C2); }
    assert(A2 == false);
    cout << "Case passed ...\n";
    bool A3 = true, C3 = false;
    cout << "Case 3: Aaron alive, Charlie dead\n";
    for (int i = 0; i < 50; i++) { A3 = true; C3 = false; Bob_shoots(A3, C3); }
    assert(C3 == false);
    cout << "Case passed ...\n\n";
}

void test_Charlie_shoots(void) {
    cout << "Unit Testing 4: Function Charlie_shoots(Aaron_alive, Bob_alive)\n";
    bool A1 = true, B1 = true;
    cout << "Case 1: Aaron alive, Bob alive\n";
    Charlie_shoots(A1, B1);
    assert(B1 == false && A1 == true); // Charlie kills Bob (more accurate)
    cout << "Case passed ...\n";
    bool A2 = false, B2 = true;
    cout << "Case 2: Aaron dead, Bob alive\n";
    Charlie_shoots(A2, B2);
    assert(B2 == false && A2 == false);
    cout << "Case passed ...\n";
    bool A3 = true, B3 = false;
    cout << "Case 3: Aaron alive, Bob dead\n";
    Charlie_shoots(A3, B3);
    assert(A3 == false && B3 == false);
    cout << "Case passed ...\n\n";
}

void test_Aaron_shoots2(void) {
    cout << "Unit Testing 5: Function Aaron_shoots2(Bob_alive, Charlie_alive)\n";
    bool B1 = true, C1 = true;
    cout << "Case 1: Bob alive, Charlie alive\n";
    Aaron_shoots2(B1, C1);
    assert(B1 == true && C1 == true); // intentional miss: both still alive
    cout << "Case passed ...\n";
    bool B2 = false, C2 = true;
    cout << "Case 2: Bob dead, Charlie alive\n";
    for (int i = 0; i < 50; i++) { B2 = false; C2 = true; Aaron_shoots2(B2, C2); }
    assert(B2 == false);
    cout << "Case passed ...\n";
    bool B3 = true, C3 = false;
    cout << "Case 3: Bob alive, Charlie dead\n";
    for (int i = 0; i < 50; i++) { B3 = true; C3 = false; Aaron_shoots2(B3, C3); }
    assert(C3 == false);
    cout << "Case passed ...\n\n";
}   