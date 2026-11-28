/*
 * A275848  Permutation of natural numbers: a(0) = 0, a(A255411(n)) =
 *          A153880(a(n)), a(A256450(n)) = A273670(n).
 * https://oeis.org/A275848
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0)=0; for n>=1, if n has no digit 1 in factorial base (n =
 *            A255411(m)) then a(n) = A153880(a(m)), where m shifts n right
 *            one factorial digit and decrements nonzero digits; otherwise n =
 *            A256450(k) and a(n) = A273670(k)
 * Range:     u8 n <= 225, u16 n <= 5039, u32 n <= 5039, u64 n <= 5039,
 *            u128 n <= 5039, big any n
 * Validated: full, pass, 5040 terms through n = 5039 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A273670_cache = NULL;
static idx_t A273670_csz = 0;
static idx_t A273670_cap = 0;

static bool A273670_has_max(seq_t x)
{
    seq_t n = x;
    seq_t k = 1;
    while (n > 0) {
        seq_t mod = k + 1;
        seq_t d = n % mod;
        if (d == k) return true;
        n = n / mod;
        k = k + 1;
    }
    return false;
}

static seq_t A273670_a(idx_t n)
{
    if (!A273670_cache) {
        A273670_cap = 64;
        A273670_cache = mem_new(seq_t, (size_t)A273670_cap);
        if (!A273670_cache) abort();
        A273670_cache[0] = 1;
        A273670_csz = 1;
    }
    while (A273670_csz <= n) {
        seq_t cand = A273670_cache[A273670_csz - 1] + 1;
        while (!A273670_has_max(cand)) cand = cand + 1;
        if (A273670_csz >= A273670_cap) {
            A273670_cap *= 2;
            seq_t *p = mem_resize(seq_t, A273670_cache, (size_t)A273670_cap);
            if (!p) abort();
            A273670_cache = p;
        }
        A273670_cache[A273670_csz++] = cand;
    }
    return A273670_cache[n];
}

/* A153880: shift factorial base digits left */
static seq_t A153880_a(seq_t n)
{
    seq_t result = 0;
    seq_t fac = 2;
    seq_t i = 1;
    while (n > 0) {
        seq_t d = n % (i + 1);
        result += d * fac;
        n = n / (i + 1);
        fac *= (i + 2);
        ++i;
    }
    return result;
}

static seq_t A275848_rec(seq_t n)
{
    if (n == 0) return 0;

    unsigned char dig[48];
    seq_t fct[48];
    int L = 0;
    seq_t t = n;
    bool hasone = false;
    while (t > 0) {
        seq_t base = (seq_t)(L + 2);
        int d = (int)(t % base);
        dig[L++] = (unsigned char)d;
        if (d == 1) hasone = true;
        t = t / base;
    }

    if (!hasone) {
        /* inverse of A255411 */
        seq_t m = 0;
        seq_t f = 1;
        for (int j = 1; j < L; j++) {
            int d = dig[j];
            int e = d ? d - 1 : 0;
            m += (seq_t)e * f;
            f *= (seq_t)(j + 1);
        }
        return A153880_a(A275848_rec(m));
    }

    /* count numbers in [0,n] with no digit 1 */
    fct[0] = 1;
    for (int j = 1; j < L; j++) fct[j] = fct[j - 1] * (seq_t)j;
    seq_t c = 0;
    bool stopped = false;
    for (int j = L - 1; j >= 0; j--) {
        int d = dig[j];
        int smaller = d - (d > 1 ? 1 : 0);
        c += (seq_t)smaller * fct[j];
        if (d == 1) { stopped = true; break; }
    }
    if (!stopped) c += 1;
    seq_t withone = n + 1 - c;
    seq_t k = withone - 1;
    return A273670_a((idx_t)(long long)k);
}

seq_t a(idx_t n)
{
    return A275848_rec((seq_t)n);
}
