/*
 * A174892  a(n) = A074206(n) - A174889(n).
 * https://oeis.org/A174892
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A074206(n) - A174889(n), where A074206(n) is the number
 *            of ordered factorizations of n (H(1)=1, H(n)=Sum_{d|n, d<n}
 *            H(d)) and A174889(n) = 0 if mu(n) = -1, else 1
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A174892_mu_is_minus1(idx_t n)
{
    int cnt = 0;
    idx_t t = n;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            ++cnt;
            t /= p;
            if (t % p == 0)
                return false;
        }
    }
    if (t > 1)
        ++cnt;
    return (cnt & 1) != 0;
}

seq_t a(idx_t n)
{
    size_t cap = 16, cnt = 0;
    idx_t *d = (idx_t *)malloc(cap * sizeof(idx_t));
    for (idx_t i = 1; i <= n / i; ++i) {
        if (n % i == 0) {
            if (cnt + 2 > cap) {
                cap *= 2;
                d = (idx_t *)realloc(d, cap * sizeof(idx_t));
            }
            d[cnt++] = i;
            if (n / i != i)
                d[cnt++] = n / i;
        }
    }
    /* insertion sort */
    for (size_t i = 1; i < cnt; ++i) {
        idx_t v = d[i];
        size_t j = i;
        while (j > 0 && d[j - 1] > v) {
            d[j] = d[j - 1];
            --j;
        }
        d[j] = v;
    }
    seq_t *H = mem_new(seq_t, cnt);
    H[0] = (seq_t)1;
    for (size_t i = 1; i < cnt; ++i) {
        seq_t s = (seq_t)0;
        for (size_t j = 0; j < i; ++j)
            if (d[i] % d[j] == 0)
                s += H[j];
        H[i] = s;
    }
    seq_t res = H[cnt - 1];
    mem_free(H);
    free(d);
    if (!A174892_mu_is_minus1(n))
        res -= (seq_t)1;
    return res;
}
