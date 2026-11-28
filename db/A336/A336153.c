/*
 * A336153  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A007814(1+i) = A007814(1+j) and A009194(i) = A009194(j), for
 *          all i, j >= 1.
 * https://oeis.org/A336153
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of the pairs [A007814(1+n),
 *            A009194(n)]; computed by assigning indices in order of first
 *            occurrence (incremental, memoized)
 * Range:     u8 n <= 107, u16 n <= 17639, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t A336153_sigma(idx_t n)
{
    seq_t sum = 0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += (seq_t)d;
            idx_t d2 = n / d;
            if (d2 != d) sum += (seq_t)d2;
        }
    }
    return sum;
}

static void A336153_pair(idx_t n, seq_t *p, seq_t *g)
{
    idx_t m = n + 1;
    seq_t c = 0;
    while ((m & 1) == 0) { c++; m >>= 1; }
    *p = c;
    *g = gcd((seq_t)n, A336153_sigma(n));
}

static seq_t *A336153_k1 = 0;
static seq_t *A336153_k2 = 0;
static idx_t A336153_cnt = 0;
static idx_t A336153_cap = 0;
static idx_t A336153_done = 0;

static idx_t A336153_find(seq_t p, seq_t g)
{
    for (idx_t i = 0; i < A336153_cnt; ++i)
        if (A336153_k1[i] == p && A336153_k2[i] == g) return i;
    return A336153_cnt;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A336153_cap == 0) {
        A336153_cap = 64;
        A336153_k1 = mem_new(seq_t, (size_t)A336153_cap);
        A336153_k2 = mem_new(seq_t, (size_t)A336153_cap);
    }
    while (A336153_done < n) {
        idx_t k = A336153_done + 1;
        seq_t p, g;
        A336153_pair(k, &p, &g);
        idx_t f = A336153_find(p, g);
        if (f == A336153_cnt) {
            if (A336153_cnt == A336153_cap) {
                A336153_cap *= 2;
                A336153_k1 = mem_resize(seq_t, A336153_k1, (size_t)A336153_cap);
                A336153_k2 = mem_resize(seq_t, A336153_k2, (size_t)A336153_cap);
            }
            A336153_k1[A336153_cnt] = p;
            A336153_k2[A336153_cnt] = g;
            A336153_cnt++;
        }
        A336153_done = k;
    }
    seq_t p, g;
    A336153_pair(n, &p, &g);
    return (seq_t)(A336153_find(p, g) + 1);
}
