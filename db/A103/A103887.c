/*
 * A103887  Position of p(n) in rearrangement of prime numbers A103886.
 * https://oeis.org/A103887
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of prime(n) in A103886; if prime(n) is the k-th
 *            prime with tau(p-1)<tau(p+1), tau equal, or tau(p-1)>tau(p+1),
 *            then a(n) = 3k-2, 3k-1 or 3k respectively (divisor-count sieve)
 * Range:     u8 n <= 19, u16 n <= 19, u32 n <= 19, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *a103887_cache = NULL;
static idx_t a103887_have = 0;

static void a103887_build(idx_t m) {
    double dm = (double)m + 10.0;
    double lg = 1.0, x = dm;
    while (x > 2.718281828) { x /= 2.718281828; lg += 1.0; }
    idx_t L = (idx_t)(dm * (lg + 2.0)) + 100;
    for (;;) {
        uint32_t *d = (uint32_t *)calloc((size_t)L + 3, sizeof(uint32_t));
        if (!d) return;
        for (idx_t i = 1; i <= L + 1; i++)
            for (idx_t j = i; j <= L + 1; j += i) d[j]++;
        seq_t *arr = mem_new(seq_t, m);
        idx_t c0 = 0, c1 = 0, c2 = 0, cnt = 0;
        for (idx_t p = 2; p <= L && cnt < m; p++) {
            if (d[p] != 2) continue;
            uint32_t t1 = d[p - 1], t2 = d[p + 1];
            seq_t pos;
            if (t1 < t2) { c0++; pos = (seq_t)3 * (seq_t)c0 - 2; }
            else if (t1 == t2) { c1++; pos = (seq_t)3 * (seq_t)c1 - 1; }
            else { c2++; pos = (seq_t)3 * (seq_t)c2; }
            arr[cnt++] = pos;
        }
        free(d);
        if (cnt >= m) {
            if (a103887_cache) mem_free(a103887_cache);
            a103887_cache = arr;
            a103887_have = m;
            return;
        }
        mem_free(arr);
        L *= 2;
    }
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (n > a103887_have) {
        idx_t m = a103887_have * 2;
        if (m < n) m = n;
        if (m < 64) m = 64;
        a103887_build(m);
    }
    return a103887_cache[n - 1];
}
