/*
 * A085197  Positions of ones in A007001. Repeating part in each
 *          sub-permutation A082315[A014137(n-1)..A014138(n-1)] normalized to
 *          begin from 1.
 * https://oeis.org/A085197
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A080336(n-1) + n, where A080336(m) = Sum_{k=1..m}
 *            A007001(k), A080336(0) = 0
 * Range:     u8 n <= 83, u16 n <= 16796, u32 n <= 16796, u64 n <= 16796,
 *            u128 n <= 16796, big any n
 * Validated: full, pass, 16796 terms through n = 16796 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

static unsigned int *A007001_s = NULL;
static idx_t A007001_len = 0;
static idx_t A007001_cap = 0;
static idx_t A007001_next = 1;

static unsigned int A007001_a(idx_t n) {
    if (A007001_s == NULL) {
        A007001_cap = 64;
        A007001_s = (unsigned int *)malloc((size_t)(A007001_cap + 1) * sizeof(unsigned int));
        A007001_s[1] = 1;
        A007001_len = 0;
        A007001_next = 1;
    }
    while (A007001_len < n) {
        unsigned int k = A007001_s[A007001_next];
        idx_t need = A007001_len + (idx_t)k + 1;
        if (need > A007001_cap) {
            idx_t nc = A007001_cap * 2;
            while (nc < need) nc *= 2;
            A007001_s = (unsigned int *)realloc(A007001_s, (size_t)(nc + 1) * sizeof(unsigned int));
            A007001_cap = nc;
        }
        for (unsigned int j = 1; j <= k + 1; j++) {
            A007001_s[++A007001_len] = j;
        }
        A007001_next++;
    }
    return A007001_s[n];
}

seq_t a(idx_t n) {
    static idx_t last_m = 0;
    static seq_t last_v = 0;
    idx_t m = n - 1;
    idx_t i = 0;
    seq_t sum = 0;
    if (m >= last_m) {
        i = last_m;
        sum = last_v;
    }
    for (i = i + 1; i <= m; i++) {
        sum += (seq_t)A007001_a(i);
    }
    if (m >= last_m) {
        last_m = m;
        last_v = sum;
    }
    return sum + (seq_t)n;
}
