/*
 * A177852  prime(n)-A177687(n).
 * https://oeis.org/A177852
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, less
 * Formula:   a(n) = prime(n) - C(L, w), where L = binary length of prime(n)
 *            and w = its number of 1 bits (A000040(n) - A177687(n)); primes
 *            by sieve of Eratosthenes
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *a177852_pr = NULL;
static size_t a177852_cnt = 0;
static uint64_t a177852_lim = 0;

static void a177852_ensure(idx_t n)
{
    while ((idx_t)a177852_cnt < n) {
        uint64_t lim = a177852_lim < 64 ? 64 : a177852_lim * 2;
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j;
        size_t cnt = 0;
        uint64_t *arr;
        if (!comp) return;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i)
                    comp[j] = 1;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) cnt++;
        arr = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        if (!arr) { free(comp); return; }
        cnt = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) arr[cnt++] = i;
        free(comp);
        free(a177852_pr);
        a177852_pr = arr;
        a177852_cnt = cnt;
        a177852_lim = lim;
    }
}

static seq_t a177852_binom(uint64_t n, uint64_t k)
{
    seq_t res = 1;
    uint64_t i;
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    for (i = 1; i <= k; i++) {
        res = res * (seq_t)(n - k + i) / (seq_t)i;
    }
    return res;
}

seq_t a(idx_t n)
{
    uint64_t p, len = 0, w = 0, t;
    if (n < 1) return 0;
    a177852_ensure(n);
    if ((idx_t)a177852_cnt < n) return 0;
    p = a177852_pr[n - 1];
    for (t = p; t; t >>= 1) {
        len++;
        w += t & 1;
    }
    return (seq_t)p - a177852_binom(len, w);
}
