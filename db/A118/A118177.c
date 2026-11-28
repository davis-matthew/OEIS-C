/*
 * A118177  a(n) = number of positive divisors of A118176(n).
 * https://oeis.org/A118177
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000005(A118176(n)); A118176(1) = 1, A118176(n) = (n-1) -
 *            #{i<n : d(A118176(i)) == d(n)}
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   mem, num_divisors
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/num_divisors.h"
#include "../utils/mem.h"

#define A118177_MAXDIV 2048

static seq_t *A118177_vals = NULL;
static size_t A118177_len = 0;
static size_t A118177_cap = 0;
static unsigned int A118177_freq[A118177_MAXDIV] = {0};

static void A118177_ensure(size_t n)
{
    if (A118177_cap < n) {
        size_t nc = A118177_cap ? A118177_cap * 2 : 64;
        while (nc < n) nc *= 2;
        A118177_vals = mem_resize(seq_t, A118177_vals, nc);
        A118177_cap = nc;
    }
}

static seq_t A118176_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A118177_len < n) {
        A118177_ensure((size_t)n);
        for (idx_t cur = A118177_len + 1; cur <= n; ++cur) {
            if (cur == 1) {
                A118177_vals[A118177_len++] = (seq_t)1;
                uint64_t d1 = num_divisors((uint64_t)1);
                if (d1 < A118177_MAXDIV) A118177_freq[d1]++;
                continue;
            }
            uint64_t dc = num_divisors((uint64_t)cur);
            unsigned int same = 0;
            if (dc < A118177_MAXDIV) same = A118177_freq[dc];
            uint64_t vu = (uint64_t)(cur - 1) - (uint64_t)same;
            A118177_vals[A118177_len++] = (seq_t)vu;
            uint64_t dv = num_divisors(vu);
            if (dv < A118177_MAXDIV) A118177_freq[dv]++;
        }
    }
    return A118177_vals[n - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t v = A118176_a(n);
    uint64_t u = (uint64_t)v;
    return (seq_t)num_divisors(u);
}
