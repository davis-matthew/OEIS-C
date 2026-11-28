/*
 * A272329  Indices of records in A272328.
 * https://oeis.org/A272329
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m such that A272328(m) = n, where * A272328(m) =
 *            #{1<=k<=m : phi(m) = phi(m+k)}. * Computed by a sieve: phi up to
 *            2L, indices bucketed by phi value, * counts via binary search; L
 *            doubled until value n first appears
 * Range:     u8 n <= 11, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A272329_first = NULL;   /* first[v] = least m with count v */
static uint64_t  A272329_L = 0;          /* all m <= L scanned */

static uint64_t A272329_lower(const uint32_t *arr, uint64_t lo, uint64_t hi, uint64_t key)
{
    /* first position in [lo,hi) with arr[pos] > key */
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if ((uint64_t)arr[mid] <= key) lo = mid + 1; else hi = mid;
    }
    return lo;
}

static void A272329_compute(uint64_t L)
{
    uint64_t M = 2 * L;
    uint32_t *phi = (uint32_t *)malloc((size_t)(M + 1) * sizeof(uint32_t));
    uint64_t *start = (uint64_t *)calloc((size_t)(M + 2), sizeof(uint64_t));
    uint32_t *pos = (uint32_t *)malloc((size_t)(M + 1) * sizeof(uint32_t));
    uint64_t *fill = (uint64_t *)malloc((size_t)(M + 2) * sizeof(uint64_t));
    uint64_t *first = (uint64_t *)calloc((size_t)(L + 2), sizeof(uint64_t));
    if (!phi || !start || !pos || !fill || !first) exit(EXIT_FAILURE);

    for (uint64_t i = 0; i <= M; ++i) phi[i] = (uint32_t)i;
    for (uint64_t q = 2; q <= M; ++q)
        if (phi[q] == (uint32_t)q)
            for (uint64_t j = q; j <= M; j += q)
                phi[j] -= phi[j] / (uint32_t)q;

    /* bucket indices 1..M by phi value (phi <= M) */
    for (uint64_t i = 1; i <= M; ++i) start[phi[i] + 1]++;
    for (uint64_t v = 1; v <= M + 1; ++v) start[v] += start[v - 1];
    for (uint64_t v = 0; v <= M + 1; ++v) fill[v] = start[v];
    for (uint64_t i = 1; i <= M; ++i) pos[fill[phi[i]]++] = (uint32_t)i;

    for (uint64_t m = 1; m <= L; ++m) {
        uint32_t v = phi[m];
        uint64_t lo = start[v], hi = start[v + 1];
        uint64_t a1 = A272329_lower(pos, lo, hi, m);
        uint64_t a2 = A272329_lower(pos, lo, hi, 2 * m);
        uint64_t c = a2 - a1;
        if (c <= L && first[c] == 0) first[c] = m;
    }

    free(phi); free(start); free(pos); free(fill);
    free(A272329_first);
    A272329_first = first;
    A272329_L = L;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    for (;;) {
        if (A272329_first && (uint64_t)n <= A272329_L && A272329_first[n] != 0)
            return (seq_t)A272329_first[n];
        uint64_t L = A272329_L ? A272329_L * 2 : 1024;
        while (L < (uint64_t)n) L *= 2;
        A272329_compute(L);
    }
}
