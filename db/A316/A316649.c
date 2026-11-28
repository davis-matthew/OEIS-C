/*
 * A316649  Triangle read by rows in which T(n,k) is the number of length k
 *          chains from (0,0) to (n,n) of the poset [n] X [n] ordered by the
 *          product order, 0 <= k <= 2n, n>=0.
 * https://oeis.org/A316649
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   r = floor(sqrt n), k = n - r^2: a(n) = Sum_{s=0..k} (-1)^s C(k,s) C(r+k-s-1, r)^2; a(0) = 1,
 *            0 for k = 0
 * Range:     u8 n <= 19, u16 n <= 43, u32 n <= 132, u64 n <= 424,
 *            u128 n <= 1561, big any n
 * Validated: full, pass, 10201 terms through n = 10200 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Pascal's triangle by additions (exact mod 2^w in fixed widths) */
static seq_t *PC = NULL;
static uint64_t R = 0;

static seq_t C(uint64_t n, uint64_t k)
{
    if (k > n) return 0;
    if (n > R || !PC) {
        uint64_t NR = R ? R : 64;
        while (NR < n) NR *= 2;
        mem_free(PC);
        PC = mem_new(seq_t, (NR + 1) * (NR + 1));
        for (uint64_t i = 0; i <= NR; i++) {
            PC[i * (NR + 1)] = 1;
            for (uint64_t j = 1; j <= i; j++) PC[i * (NR + 1) + j] = PC[(i - 1) * (NR + 1) + j - 1] + (j < i ? PC[(i - 1) * (NR + 1) + j] : (seq_t)0);
        }
        R = NR;
    }
    return PC[n * (R + 1) + k];
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, r = 0;
    if (N == 0) return 1;
    while ((r + 1) * (r + 1) <= N) r++;
    uint64_t k = N - r * r;
    if (k == 0) return 0;
    seq_t s = 0;
    for (uint64_t q = 0; q <= k; q++) {
        if (r + k < q + 1) continue;
        seq_t c2 = C(r + k - q - 1, r), t = C(k, q) * c2 * c2;
        if (q & 1) s -= t; else s += t;
    }
    return s;
}
