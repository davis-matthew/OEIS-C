/*
 * A115822  Sequence A115821 in binary.
 * https://oeis.org/A115822
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007088(A115821(n)), where A115821 lists i with (6*i &
 *            15*i) == 0; the nth such i is found by a carry-state automaton
 *            count and then unranked bit by bit
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 66, u64 n <= 5252,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A115822_MAXK 256
#define A115822_CAP (1ULL << 56)

static unsigned long long A115822_W[A115822_MAXK + 1][90];
static int A115822_init_done = 0;

/* one step: returns 1 on conflict, else updates state */
static int A115822_step(int *c1, int *c2, int b) {
    int s1 = 6 * b + *c1;
    int s2 = 15 * b + *c2;
    if ((s1 & 1) && (s2 & 1)) return 1;
    *c1 = s1 >> 1;
    *c2 = s2 >> 1;
    return 0;
}

static int A115822_flush_ok(int c1, int c2) {
    for (int t = 0; t < 8; t++) {
        if (A115822_step(&c1, &c2, 0)) return 0;
    }
    return (c1 == 0 && c2 == 0);
}

static void A115822_init(void) {
    int j, s, b;
    if (A115822_init_done) return;
    A115822_init_done = 1;
    for (j = 0; j <= A115822_MAXK; j++)
        for (s = 0; s < 90; s++) A115822_W[j][s] = 0;
    A115822_W[0][0] = 1;
    for (j = 0; j < A115822_MAXK; j++) {
        for (s = 0; s < 90; s++) {
            unsigned long long w = A115822_W[j][s];
            if (!w) continue;
            for (b = 0; b < 2; b++) {
                int c1 = s / 15, c2 = s % 15;
                if (A115822_step(&c1, &c2, b)) continue;
                int t = c1 * 15 + c2;
                unsigned long long v = A115822_W[j + 1][t] + w;
                if (v > A115822_CAP) v = A115822_CAP;
                A115822_W[j + 1][t] = v;
            }
        }
    }
}

/* count completions: low p bits free, bits p..k-1 fixed */
static unsigned long long A115822_count(int p, int k, const int *bits) {
    unsigned long long total = 0;
    for (int s = 0; s < 90; s++) {
        unsigned long long w = A115822_W[p][s];
        if (!w) continue;
        int c1 = s / 15, c2 = s % 15, bad = 0;
        for (int q = p; q < k; q++) {
            if (A115822_step(&c1, &c2, bits[q])) { bad = 1; break; }
        }
        if (bad || !A115822_flush_ok(c1, c2)) continue;
        total += w;
    }
    return total;
}

seq_t a(idx_t n) {
    int bits[A115822_MAXK + 1];
    int k, p;
    unsigned long long r = (unsigned long long)n;
    A115822_init();
    for (k = 0; k <= A115822_MAXK; k++) {
        if (A115822_count(k, k, bits) > r) break;
    }
    if (k > A115822_MAXK) k = A115822_MAXK;
    for (p = k - 1; p >= 0; p--) {
        bits[p] = 0;
        unsigned long long c = A115822_count(p, k, bits);
        if (r < c) {
            bits[p] = 0;
        } else {
            r -= c;
            bits[p] = 1;
        }
    }
    seq_t result = 0;
    for (p = k - 1; p >= 0; p--) {
        result = result * 10 + (seq_t)bits[p];
    }
    return result;
}
