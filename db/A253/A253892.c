/*
 * A253892  Permutation of natural numbers: a(n) = A243071(A245612(n)).
 * https://oeis.org/A253892
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A243071(A245612(n)), where A245612(n) =
 *            A048673(A163511(n)), and A243071 comes from the prime
 *            factorization: a(1)=0, a(2)=1, a(2n)=2*a(n), a(2n+1) = 1 +
 *            2*a(A064989(2n+1))
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 16, u64 n <= 16, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define A253892_LIMIT (1u << 20)

static uint32_t *A253892_primes = NULL;
static size_t A253892_np = 0;

static void A253892_init(void)
{
    uint32_t i, j;
    unsigned char *comp;
    if (A253892_primes) return;
    comp = (unsigned char *)calloc(A253892_LIMIT + 1, 1);
    A253892_primes = (uint32_t *)malloc(sizeof(uint32_t) * 90000);
    for (i = 2; i <= A253892_LIMIT; ++i) {
        if (!comp[i]) {
            A253892_primes[A253892_np++] = i;
            if ((uint64_t)i * i <= A253892_LIMIT)
                for (j = i * i; j <= A253892_LIMIT; j += i) comp[j] = 1;
        }
    }
    free(comp);
}

/* A245612(n) as a native 128-bit integer */
static unsigned __int128 A253892_A245612(idx_t n)
{
    int r = 0;
    idx_t prev = 0, bitpos = 1, tmp = n;
    unsigned __int128 prod = 1;
    if (n == 0) return 1;
    while (tmp) {
        if (tmp & 1) {
            idx_t e, k;
            unsigned __int128 base;
            ++r;
            e = bitpos - prev - 1;
            base = A253892_primes[r]; /* prime(r+1) */
            for (k = 0; k < e; ++k) prod *= base;
            prev = bitpos;
        }
        ++bitpos;
        tmp >>= 1;
    }
    prod *= (unsigned __int128)A253892_primes[r];
    return (prod + 1) / 2;
}

seq_t a(idx_t n)
{
    unsigned __int128 v;
    size_t idx[128];
    unsigned ex[128];
    size_t cnt = 0, i, j, s, nbits, cap;
    unsigned char *bits;
    seq_t res;

    A253892_init();
    v = A253892_A245612(n);
    if (v == 1) return (seq_t)0;

    /* factor v: idx = 1-based prime index */
    for (i = 0; i < A253892_np; ++i) {
        unsigned __int128 p = A253892_primes[i];
        if (p * p > v) break;
        if (v % p == 0) {
            unsigned e = 0;
            while (v % p == 0) { v /= p; ++e; }
            idx[cnt] = i + 1; ex[cnt] = e; ++cnt;
        }
    }
    if (v > 1) {
        size_t lo = 0, hi = A253892_np;
        if (v > (unsigned __int128)A253892_LIMIT) return (seq_t)0; /* infeasible */
        while (lo < hi) {
            size_t mid = (lo + hi) / 2;
            if ((unsigned __int128)A253892_primes[mid] < v) lo = mid + 1; else hi = mid;
        }
        idx[cnt] = lo + 1; ex[cnt] = 1; ++cnt;
    }

    cap = idx[cnt - 1] + 4;
    for (i = 0; i < cnt; ++i) cap += ex[i];
    bits = (unsigned char *)malloc(cap);
    nbits = 0;
    j = 0;
    s = 0;
    for (;;) {
        unsigned k = 0, t;
        if (j < cnt && idx[j] == s + 1) k = ex[j++];
        for (t = 0; t < k; ++t) bits[nbits++] = 0;
        if (j == cnt) {
            /* only a power of 2 remains (k >= 1) */
            --nbits;
            bits[nbits++] = 1;
            break;
        }
        bits[nbits++] = 1;
        ++s;
    }

    res = (seq_t)0;
    for (i = nbits; i-- > 0;) {
        res = res * (seq_t)2;
        if (bits[i]) res = res + (seq_t)1;
    }
    free(bits);
    return res;
}
