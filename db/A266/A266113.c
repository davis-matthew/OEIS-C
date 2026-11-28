/*
 * A266113  a(n) = number of integers k <= n which are least siblings in
 *          A263267-tree (see A266114).
 * https://oeis.org/A266113
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A266112(k), where A266112(k) = 1 if no j < k
 *            has j - tau(j) = k - tau(k), else 0 (computed by a divisor-count
 *            sieve)
 * Range:     u8 n <= 376, u16 n <= 97430, u32 n <= 124340, u64 n <= 124340,
 *            u128 n <= 124340, big any n
 * Validated: full, pass, 124340 terms through n = 124340 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    uint32_t *tau = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    unsigned char *seen = (unsigned char *)calloc(N + 1, 1);
    size_t i, j;
    seq_t cnt = 0;
    if (!tau || !seen) abort();
    for (i = 1; i <= N; i++)
        for (j = i; j <= N; j += i) tau[j]++;
    for (i = 1; i <= N; i++) {
        size_t d = i - tau[i];
        if (!seen[d]) {
            seen[d] = 1;
            cnt++;
        }
    }
    free(tau);
    free(seen);
    return cnt;
}
