/*
 * A237122  Smallest lucky number that is divisible by n-th lucky number.
 * https://oeis.org/A237122
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = smallest odd multiple L*j (j >= 3) of L =
 *            A000959(n) that is itself a lucky number; luckies sieved with a
 *            Fenwick tree, membership tested by back-tracking the sieve
 *            position
 * Range:     u8 n <= 12, u16 n <= 299, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A237122_lk = NULL;
static uint64_t A237122_cnt = 0;
static uint64_t A237122_B = 0;

static void A237122_build(uint64_t B) {
    uint64_t M = (B + 1) / 2, i, k, cnt, pw, w;
    int32_t *fw = (int32_t *)malloc((M + 1) * sizeof(int32_t));
    unsigned char *alive = (unsigned char *)malloc(M + 1);
    uint64_t LOG = 1;
    for (i = 1; i <= M; i++) { fw[i] = (int32_t)(i & (~i + 1)); alive[i] = 1; }
    while (LOG * 2 <= M) LOG *= 2;
    cnt = M;
    for (k = 1; k < cnt; k++) {
        uint64_t t = k + 1, pos = 0, s, q;
        for (pw = LOG; pw; pw >>= 1)
            if (pos + pw <= M && (uint64_t)fw[pos + pw] < t) { pos += pw; t -= (uint64_t)fw[pos]; }
        s = 2 * (pos + 1) - 1;
        if (s > cnt) break;
        for (q = (cnt / s) * s; q >= s; q -= s) {
            uint64_t tt = q, p2 = 0, x;
            for (pw = LOG; pw; pw >>= 1)
                if (p2 + pw <= M && (uint64_t)fw[p2 + pw] < tt) { p2 += pw; tt -= (uint64_t)fw[p2]; }
            p2++;
            alive[p2] = 0;
            for (x = p2; x <= M; x += x & (~x + 1)) fw[x]--;
        }
        cnt -= cnt / s;
    }
    free(A237122_lk);
    A237122_lk = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));
    w = 0;
    for (i = 1; i <= M; i++) if (alive[i]) A237122_lk[w++] = 2 * i - 1;
    A237122_cnt = w;
    A237122_B = B;
    free(fw);
    free(alive);
}

/* 1 = lucky, 0 = not lucky, -1 = need more lucky numbers */
static int A237122_member(uint64_t x) {
    uint64_t p = (x + 1) / 2, k;
    for (k = 1; k < A237122_cnt; k++) {
        uint64_t s = A237122_lk[k];
        if (s > p) return 1;
        if (p % s == 0) return 0;
        p -= p / s;
    }
    return -1;
}

seq_t a(idx_t n) {
    uint64_t L, j;
    if (A237122_B == 0) A237122_build(4096);
    while (A237122_cnt < n) A237122_build(A237122_B * 2 > (uint64_t)n * 32 ? A237122_B * 2 : (uint64_t)n * 32);
    L = A237122_lk[n - 1];
    for (j = 3;; j += 2) {
        uint64_t x = L * j;
        int r;
        while ((r = A237122_member(x)) < 0) A237122_build(A237122_B * 2);
        if (r == 1) return (seq_t)x;
    }
}
