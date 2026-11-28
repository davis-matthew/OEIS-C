/*
 * A143981  The number of unigraphical partitions of 2m; that is, the number
 *          of partitions of 2m which are realizable as the degree sequence of
 *          one and only one graph (where loops are not allowed but multiple
 *          edges are allowed).
 * https://oeis.org/A143981
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000041(n) + A001399(n-3) + A000005(n+1) + A083039(n-2) +
 *            n - 5 for n >= 3; a(1) = 1, a(2) = 3
 * Range:     u8 n <= 15, u16 n <= 43, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A000041_memo = NULL;
static size_t A000041_cap = 0;
static size_t A000041_len = 0;

static seq_t A000041_a(idx_t n)
{
    size_t need = (size_t)n + 1;
    if (need > A000041_cap) {
        size_t cap = A000041_cap ? A000041_cap : 64;
        size_t i;
        while (cap < need) cap *= 2;
        seq_t *m = mem_new(seq_t, cap);
        for (i = 0; i < A000041_len; i++) m[i] = A000041_memo[i];
        A000041_memo = m;
        A000041_cap = cap;
    }
    while (A000041_len < need) {
        size_t m = A000041_len;
        seq_t pos = 0, neg = 0;
        if (m == 0) {
            pos = 1;
        } else {
            size_t k;
            for (k = 1;; k++) {
                size_t g1 = k * (3 * k - 1) / 2;
                size_t g2 = k * (3 * k + 1) / 2;
                if (g1 > m) break;
                if (k & 1) {
                    pos += A000041_memo[m - g1];
                    if (g2 <= m) pos += A000041_memo[m - g2];
                } else {
                    neg += A000041_memo[m - g1];
                    if (g2 <= m) neg += A000041_memo[m - g2];
                }
            }
        }
        A000041_memo[m] = pos - neg;
        A000041_len++;
    }
    return A000041_memo[n];
}

static seq_t A001399_a(idx_t n)
{
    seq_t n3 = (seq_t)n + 3;
    return (n3 * n3 + 6) / 12;
}

static seq_t A000005_a(idx_t n)
{
    seq_t result = 1;
    idx_t m = n;
    idx_t p;
    if (m == 0) return (seq_t)0;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            result *= (seq_t)(e + 1);
        }
    }
    if (m > 1) result *= 2;
    return result;
}

static seq_t A083039_a(idx_t n)
{
    seq_t res = 1;
    if ((n % 2) == 0) res++;
    if ((n % 3) == 0) res++;
    return res;
}

seq_t a(idx_t n)
{
    seq_t s;
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)3;
    s = A000041_a(n) + A001399_a(n - 3) + A000005_a(n + 1) + A083039_a(n - 2);
    s += (seq_t)n;
    s -= 5;
    return s;
}
