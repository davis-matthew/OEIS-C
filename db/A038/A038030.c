/*
 * A038030  Indices of incrementally largest values of A038025.
 * https://oeis.org/A038030
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th strict left-to-right record (new
 *            maximum) of A038025; computed by search
 * Range:     u8 n <= 10, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   gcd, is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static bool A038030_fits_u64(seq_t v)
{
    if (sizeof(seq_t) <= 8) return true;
    return !((seq_t)UINT64_MAX < v);
}

static bool A038030_is_prime(seq_t n)
{
    if (n < 2) return false;
    if (A038030_fits_u64(n)) return is_prime_u64((uint64_t)n);
    if (n == 2 || n == 3) return true;
    if ((n & 1) == 0) return false;
    seq_t d = n - 1;
    unsigned s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    static const int bases[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    for (int i = 0; i < 12; i++) {
        seq_t b = (seq_t)bases[i];
        if (b >= n) continue;
        seq_t x = 1, pw = b % n, e = d;
        while (e > 0) {
            if (e & 1) x = (x * pw) % n;
            pw = (pw * pw) % n;
            e >>= 1;
        }
        if (x == 1 || x == n - 1) continue;
        bool cont = false;
        for (unsigned r = 1; r < s; r++) {
            x = (x * x) % n;
            if (x == n - 1) { cont = true; break; }
        }
        if (!cont) return false;
    }
    return true;
}

/* A038025: winner of the n-th Littlewood frog race */
static seq_t A038030_A038025(idx_t n)
{
    seq_t ns = (seq_t)n;
    seq_t bestP = 0;
    idx_t bestK = 0;
    for (idx_t k = 1; k <= n; ++k) {
        if (gcd(ns, (seq_t)k) != 1) continue;
        seq_t p = (seq_t)k;
        while (!A038030_is_prime(p)) p += ns;
        if (p > bestP || (p == bestP && k > bestK)) {
            bestP = p;
            bestK = k;
        }
    }
    return (seq_t)bestK;
}

seq_t a(idx_t n)
{
    static seq_t *recs = NULL;
    static idx_t nrecs = 0, cap = 0;
    static idx_t cur = 0;
    static seq_t curmax = 0;

    if (n == 0) return 0;
    while (nrecs < n) {
        cur++;
        seq_t w = A038030_A038025(cur);
        if (w > curmax) {
            curmax = w;
            if (nrecs >= cap) {
                idx_t nc = cap ? cap * 2 : 64;
                seq_t *t = mem_resize(seq_t, recs, nc);
                if (!t) abort();
                recs = t;
                cap = nc;
            }
            recs[nrecs++] = (seq_t)cur;
        }
    }
    return recs[n - 1];
}
