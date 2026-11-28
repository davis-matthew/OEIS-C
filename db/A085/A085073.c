/*
 * A085073  Smallest k such that n+k and n*k have the same prime signature, or
 *          0 if no such number exists.
 * https://oeis.org/A085073
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 with sig(n+k) = sig(n*k), sig = sorted exponent
 *            multiset (unbounded search)
 * Range:     u8 n <= 11, u16 n <= 179, u32 n <= 3000, u64 n <= 3000,
 *            u128 n <= 3000, big any n
 * Validated: full, pass, 3000 terms through n = 3000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* growing smallest-prime-factor table sp[0..L] */
static uint32_t *sp = NULL;
static uint64_t L = 0;

static void need(uint64_t x)
{
    if (x <= L) return;
    uint64_t NL = L ? L : 4096;
    while (NL < x) NL *= 2;
    free(sp);
    sp = (uint32_t *)calloc(NL + 1, sizeof(uint32_t));
    for (uint64_t i = 2; i <= NL; i++)
        if (!sp[i])
            for (uint64_t j = i; j <= NL; j += i) if (!sp[j]) sp[j] = (uint32_t)i;
    L = NL;
}

/* sorted exponent list of the product of the given numbers (merging equal primes) */
static int sig(const uint64_t *xs, int nx, uint32_t *out)
{
    uint64_t pr[64];
    uint32_t ex[64];
    int c = 0;
    for (int t = 0; t < nx; t++) {
        uint64_t x = xs[t];
        while (x > 1) {
            uint64_t p = sp[x];
            uint32_t e = 0;
            while (x % p == 0) { x /= p; e++; }
            int i = 0;
            while (i < c && pr[i] != p) i++;
            if (i == c) { pr[c] = p; ex[c] = 0; c++; }
            ex[i] += e;
        }
    }
    for (int i = 1; i < c; i++) {          /* insertion sort */
        uint32_t v = ex[i];
        int j = i - 1;
        while (j >= 0 && ex[j] > v) { ex[j + 1] = ex[j]; j--; }
        ex[j + 1] = v;
    }
    for (int i = 0; i < c; i++) out[i] = ex[i];
    return c;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint32_t s1[64], s2[64];
    need(N);
    for (uint64_t k = 1;; k++) {
        need(N + k);
        uint64_t one[1] = {N + k}, two[2] = {N, k};
        int c1 = sig(one, 1, s1), c2 = sig(two, 2, s2), eq = (c1 == c2);
        for (int i = 0; eq && i < c1; i++) eq = (s1[i] == s2[i]);
        if (eq) return (seq_t)k;
    }
}
