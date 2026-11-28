/*
 * A109402  Partial sums of A109400.
 * https://oeis.org/A109402
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} A109400(m); A109400 = blocks k: 1..k then
 *            first k primes. Computed by block summation
 * Range:     u8 n <= 60, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    /* find k with k(k-1) < n <= k(k+1) */
    uint64_t k = (uint64_t)__builtin_sqrt((double)n);
    if (k < 1) k = 1;
    while ((unsigned __int128)k * (k + 1) < n) ++k;
    while (k > 1 && (unsigned __int128)(k - 1) * k >= n) --k;

    uint64_t m = n - (k - 1) * k;   /* position within block k, 1..2k */

    uint64_t *pr = (uint64_t *)malloc((size_t)k * sizeof(uint64_t));
    if (!pr) return (seq_t)0;
    size_t cnt = 0;
    uint64_t cand = 2;
    while (cnt < (size_t)k) {
        int ok = 1;
        for (size_t i = 0; i < cnt; ++i) {
            uint64_t p = pr[i];
            if (p * p > cand) break;
            if (cand % p == 0) { ok = 0; break; }
        }
        if (ok) pr[cnt++] = cand;
        ++cand;
    }

    seq_t S = 0;
    seq_t pre = 0;         /* sum of first j primes */
    seq_t partial_pre = 0; /* sum of first (m-k) primes if m > k */
    uint64_t need = (m > k) ? (m - k) : 0;
    for (uint64_t j = 1; j <= k; ++j) {
        pre += (seq_t)pr[j - 1];
        if (j == need) partial_pre = pre;
        if (j < k)
            S += (seq_t)j * ((seq_t)j + 1) / 2 + pre;
    }
    free(pr);

    if (m <= k) {
        S += (seq_t)m * ((seq_t)m + 1) / 2;
    } else {
        S += (seq_t)k * ((seq_t)k + 1) / 2 + partial_pre;
    }
    return S;
}
