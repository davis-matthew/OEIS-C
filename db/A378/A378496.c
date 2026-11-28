/*
 * A378496  Inverse of permutation in A380856.
 * https://oeis.org/A378496
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = inverse of permutation A380856 (bits of n, length L, read
 *            in pre-order of the heap-shaped tree are placed back at their
 *            heap positions)
 * Range:     u8 n <= 255, u16 n <= 32768, u32 n <= 32768, u64 n <= 32768,
 *            u128 n <= 32768, big any n
 * Validated: full, pass, 32769 terms through n = 32768 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static void A378496_rec(int i, int L, idx_t m, int *k, seq_t *res) {
    if (i >= L) return;
    int pos = (*k)++;
    if ((m >> (L - 1 - pos)) & 1) {
        *res |= ((seq_t)1) << (L - 1 - i);
    }
    A378496_rec(2 * i + 1, L, m, k, res);
    A378496_rec(2 * i + 2, L, m, k, res);
}

seq_t a(idx_t n) {
    int L = 0;
    idx_t t = n;
    while (t) { L++; t >>= 1; }
    if (L == 0) return 0;
    seq_t res = 0;
    int k = 0;
    A378496_rec(0, L, n, &k, &res);
    return res;
}
