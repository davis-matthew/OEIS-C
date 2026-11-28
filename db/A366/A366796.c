/*
 * A366796  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A366795(i) = A366795(j) for all i, j >= 0.
 * https://oeis.org/A366796
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of A366795: a(n) = 1 +
 *            (number of distinct values among A366795(0..n-1) before the
 *            first occurrence of A366795(n)); computed by scanning, with
 *            caching
 * Range:     u8 n <= 51, u16 n <= 467, u32 n <= 15343, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t A366795_a(idx_t n)
{
    static uint64_t primes[70];
    static int np = 0;
    if (np == 0) {
        for (uint64_t c = 2; np < 70; ++c) {
            bool ok = true;
            for (int j = 0; j < np && primes[j] * primes[j] <= c; ++j)
                if (c % primes[j] == 0) { ok = false; break; }
            if (ok) primes[np++] = c;
        }
    }

    unsigned ex[70];
    for (int j = 0; j < 70; ++j) ex[j] = 0;

    idx_t m = n;
    int i = 1;
    while (m > 0) {
        if (m & 1) {
            ex[i - 1]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }

    seq_t sg = 1, ps = 1;
    for (int j = 0; j < 70; ++j) {
        if (ex[j] == 0) continue;
        seq_t p = (seq_t)primes[j];
        seq_t term = 1, pw = 1;
        for (unsigned k = 0; k < ex[j]; ++k) {
            pw *= p;
            term += pw;
        }
        sg *= term;
        seq_t pe = 1;
        for (unsigned k = 1; k < ex[j]; ++k) pe *= p;
        ps *= pe * (p + 1);
    }
    return gcd(sg, ps);
}

seq_t a(idx_t n)
{
    static seq_t *distinct = 0;     /* distinct A366795 values, in order seen */
    static uint32_t *rgs = 0;       /* a(0..done-1) */
    static size_t cap = 0;          /* capacity of both arrays */
    static size_t ndist = 0;
    static size_t done = 0; /* terms 0..done-1 computed */

    /* grow as needed: a fixed table here returned its last entry past the end */
    if ((size_t)n >= cap) {
        size_t nc = cap ? cap : 1024;
        while (nc <= (size_t)n) nc *= 2;
        distinct = mem_resize(seq_t, distinct, nc);
        rgs = mem_resize(uint32_t, rgs, nc);
        cap = nc;
    }

    while (done <= (size_t)n) {
        seq_t v = A366795_a((idx_t)done);
        size_t k = 0;
        while (k < ndist && !(distinct[k] == v)) ++k;
        if (k == ndist) {
            distinct[ndist++] = v;
        }
        rgs[done] = (uint32_t)(k + 1);
        ++done;
    }
    return (seq_t)rgs[(size_t)n];
}
