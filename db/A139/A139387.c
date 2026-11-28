/*
 * A139387  First gap of length at least n in A007951, lower end.
 * https://oeis.org/A139387
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = smallest lower end v of a gap of length >= n in the
 *            ternary sieve (A007951). Search, not a closed formula: the
 *            surviving list after stage 5 repeats with period 3^15, so its
 *            gaps go in a table. Every longer gap appears when stage k >= 6
 *            deletes L_{k-1}[t*3^k]. That merges two gaps into g_{k...
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 8, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define BASEK 5
static unsigned char *A139387_tab = 0;
static uint64_t A139387_Q = 0;               /* elements per period of L_5 */
static uint64_t A139387_pw[42];

static void A139387_init(void) {
    int k;
    if (A139387_tab) return;
    A139387_pw[0] = 1;
    for (k = 1; k < 42; k++) A139387_pw[k] = A139387_pw[k - 1] * 3;
    {
        uint64_t P = 1;                      /* 3^(1+2+3+4+5) = 3^15 */
        for (k = 1; k <= BASEK; k++) P *= A139387_pw[k];
        uint64_t cnt[BASEK + 1];
        for (k = 0; k <= BASEK; k++) cnt[k] = 0;
        uint64_t cap = P;                    /* upper bound on survivors */
        unsigned char *t = (unsigned char *)malloc((size_t)cap);
        uint64_t q = 0, prev = 0, m;
        for (m = 1; m <= P; m++) {
            bool dead = false;
            for (k = 1; k <= BASEK; k++) {
                if (++cnt[k] == A139387_pw[k]) { cnt[k] = 0; dead = true; break; }
            }
            if (dead) continue;
            if (q > 0) t[q - 1] = (unsigned char)(m - prev - 1);
            prev = m;
            q++;
        }
        /* next survivor after the period is 1 + P */
        t[q - 1] = (unsigned char)((1 + P) - prev - 1);
        A139387_Q = q;
        A139387_tab = t;
    }
}

/* index in L_{k-1} of the i-th element of L_k (1-based) */
static uint64_t A139387_up(int k, uint64_t i) {
    return i + (i - 1) / (A139387_pw[k] - 1);
}

/* gap between L_k[i] and L_k[i+1] */
static uint64_t A139387_gap(int k, uint64_t i) {
    while (k > BASEK) {
        uint64_t p = A139387_pw[k];
        uint64_t ip = A139387_up(k, i);
        if ((ip + 1) % p == 0)
            return A139387_gap(k - 1, ip) + A139387_gap(k - 1, ip + 1) + 1;
        i = ip;
        k--;
    }
    return A139387_tab[(i - 1) % A139387_Q];
}

/* value of L_k[i] */
static uint64_t A139387_val(int k, uint64_t i) {
    int j;
    for (j = k; j >= 1; j--) i = A139387_up(j, i);
    return i;
}

seq_t a(idx_t n) {
    A139387_init();
    uint64_t need = (uint64_t)n;
    uint64_t best = UINT64_MAX;
    uint64_t i;
    for (i = 0; i < A139387_Q; i++) {
        if ((uint64_t)A139387_tab[i] >= need) { best = A139387_val(BASEK, i + 1); break; }
    }
    uint64_t cur[42];
    bool done[42];
    int k;
    for (k = 0; k < 42; k++) { cur[k] = 1; done[k] = false; }
    uint64_t lim = (uint64_t)1 << 16;
    for (;;) {
        if (best <= lim) lim = best;
        uint64_t c[42];
        c[0] = lim;
        for (k = 1; k < 41; k++) c[k] = c[k - 1] - c[k - 1] / A139387_pw[k];
        for (k = BASEK + 1; k < 41; k++) {
            uint64_t p = A139387_pw[k];
            if (p > c[k - 1]) break;
            if (done[k]) continue;
            while (cur[k] * p - 1 <= c[k - 1]) {
                uint64_t d = cur[k] * p;
                uint64_t g = A139387_gap(k - 1, d - 1) + A139387_gap(k - 1, d) + 1;
                if (g >= need) {
                    uint64_t v = A139387_val(k - 1, d - 1);
                    if (v < best) best = v;
                    done[k] = true;
                    break;
                }
                cur[k]++;
            }
        }
        if (best <= lim) return (seq_t)best;
        lim *= 2;
    }
}
