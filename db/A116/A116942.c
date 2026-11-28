/*
 * A116942  Permutation of the natural numbers in conjunction with A116939 and
 *          A003056.
 * https://oeis.org/A116942
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003056-block start + rank: let v = A116939(n) and c =
 *            number of earlier indices k < n with A116939(k) = v; then a(n) =
 *            v*(v+1)/2 + c. A116939: a(0)=0, a(1)=1; a(n) = x+1 if x ==
 *            a(n-1) else x, where x = max frequency among a(0..n-1). Computed
 *            by direct simulation
 * Range:     u8 n <= 247, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    size_t size = (size_t)n + 3;
    size_t *freq = (size_t *)calloc(size, sizeof(size_t));
    if (!freq) return (seq_t)0;

    size_t maxFreq = 0;
    size_t prev = 0;
    size_t v = 0, c = 0;

    for (idx_t i = 0; i <= n; ++i) {
        if (i == 0) v = 0;
        else if (i == 1) v = 1;
        else v = (maxFreq == prev) ? (maxFreq + 1) : maxFreq;

        c = freq[v];
        freq[v] += 1;
        if (freq[v] > maxFreq) maxFreq = freq[v];
        prev = v;
    }

    free(freq);
    seq_t vv = (seq_t)v;
    return vv * (vv + 1) / 2 + (seq_t)c;
}
