/*
 * A195609  Numbers n such that Sum_{i=1..n} A(i) = A(n)*A(n+1)/4, where A(n)
 *          = A000069(n).
 * https://oeis.org/A195609
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m such that Sum_{i=1..m} A000069(i) =
 *            A000069(m)*A000069(m+1)/4; found by an incremental scan, using
 *            Sum_{i<=m} A000069(i) = m*(m-1) + #{k<m : popcount(k) even}
 * Range:     u8 n <= 6, u16 n <= 86, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A195609_ev(idx_t k)
{
    int p = 0;
    while (k) {
        p ^= (int)(k & 1);
        k >>= 1;
    }
    return !p;
}

static idx_t *A195609_buf = 0;
static idx_t A195609_cnt = 0;
static idx_t A195609_cap = 0;
static idx_t A195609_m = 0;

seq_t a(idx_t n)
{
    while (A195609_cnt < n) {
        idx_t m = ++A195609_m;
        int em1 = A195609_ev(m - 1);
        int em = A195609_ev(m);
        seq_t am = (seq_t)2 * (seq_t)(m - 1) + (seq_t)em1;
        seq_t am1 = (seq_t)2 * (seq_t)m + (seq_t)em;
        seq_t E = (seq_t)(m / 2);
        if (m & 1)
            E += (seq_t)em1;
        seq_t S = (seq_t)m * (seq_t)(m - 1) + E;
        if ((seq_t)4 * S == am * am1) {
            if (A195609_cnt == A195609_cap) {
                A195609_cap = A195609_cap ? A195609_cap * 2 : 1024;
                A195609_buf = (idx_t *)realloc(A195609_buf, (size_t)A195609_cap * sizeof(idx_t));
            }
            A195609_buf[A195609_cnt++] = m;
        }
    }
    return (seq_t)A195609_buf[n - 1];
}
