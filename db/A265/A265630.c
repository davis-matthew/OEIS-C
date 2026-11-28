/*
 * A265630  Numbers n > 1 such that 2^m == 1 (mod n^2), where m =
 *          A002326((n-1)/2).
 * https://oeis.org/A265630
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Every term is odd and has only the prime factors 3, 5,
 *            7, 13, 1093, 3511 (the set is closed under taking prime factors
 *            of the multiplicative orders, assuming no other Wieferich primes
 *            exist). Enumerate all such n up to 4e18 in increasing order and
 *            keep the n with ord_{n^2}(2) | ord_n(2)....
 * Range:     u8 none, u16 n <= 11, u32 n <= 41, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static const uint64_t A265630_P[6] = {3, 5, 7, 13, 1093, 3511};
static const uint64_t A265630_ORD[6] = {2, 4, 3, 12, 364, 1755};
static const int A265630_W[6] = {1, 1, 1, 1, 2, 2};
static const uint64_t A265630_BOUND = 4000000000000000000ULL;

static uint64_t *A265630_cand = NULL;
static size_t A265630_ncand = 0, A265630_capc = 0;
static uint64_t *A265630_vals = NULL;
static size_t A265630_cnt = 0;
static int A265630_ready = 0;

static uint64_t A265630_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void A265630_push(uint64_t v) {
    if (A265630_ncand == A265630_capc) {
        size_t nc = A265630_capc ? A265630_capc * 2 : 4096;
        uint64_t *q = (uint64_t *)realloc(A265630_cand, nc * sizeof(uint64_t));
        if (!q) return;
        A265630_cand = q;
        A265630_capc = nc;
    }
    A265630_cand[A265630_ncand++] = v;
}

static void A265630_dfs(int i, uint64_t n) {
    uint64_t cur;
    if (i == 6) {
        if (n > 1) A265630_push(n);
        return;
    }
    cur = n;
    for (;;) {
        A265630_dfs(i + 1, cur);
        if (cur > A265630_BOUND / A265630_P[i]) break;
        cur *= A265630_P[i];
    }
}

static int A265630_cmp(const void *x, const void *y) {
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int A265630_ok(uint64_t n) {
    int e[6], i;
    uint64_t t = n, L = 1;
    for (i = 0; i < 6; i++) {
        uint64_t p = A265630_P[i];
        e[i] = 0;
        while (t % p == 0) { t /= p; e[i]++; }
    }
    /* L = ord_n(2) = lcm over p^e || n of ord_{p^e}(2) */
    for (i = 0; i < 6; i++) {
        if (e[i] > 0) {
            uint64_t o = A265630_ORD[i];
            int k;
            for (k = 0; k < e[i] - A265630_W[i]; k++) o *= A265630_P[i];
            L = L / A265630_gcd(L, o) * o;
        }
    }
    /* need ord_{p^{2e}}(2) | L for each p */
    for (i = 0; i < 6; i++) {
        if (e[i] > 0) {
            int need = 2 * e[i] - A265630_W[i], v = 0;
            uint64_t x = L;
            if (need < 0) need = 0;
            if (L % A265630_ORD[i] != 0) return 0;
            while (x % A265630_P[i] == 0) { x /= A265630_P[i]; v++; }
            if (v < need) return 0;
        }
    }
    return 1;
}

static void A265630_init(void) {
    size_t k;
    A265630_dfs(0, 1);
    qsort(A265630_cand, A265630_ncand, sizeof(uint64_t), A265630_cmp);
    A265630_vals = (uint64_t *)malloc((A265630_ncand + 1) * sizeof(uint64_t));
    for (k = 0; k < A265630_ncand; k++)
        if (A265630_ok(A265630_cand[k])) A265630_vals[A265630_cnt++] = A265630_cand[k];
    A265630_ready = 1;
}

seq_t a(idx_t n) {
    if (!A265630_ready) A265630_init();
    if (n < 1 || n > (idx_t)A265630_cnt) return (seq_t)0;
    return (seq_t)A265630_vals[n - 1];
}
