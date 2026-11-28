/*
 * A120232  Inverse of A120231.
 * https://oeis.org/A120232
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A120231(k) = n, where A120231(k) =
 *            floor(2k/3) if that is positive and unused, else floor(3k/2);
 *            computed by direct simulation up to k = floor(3n/2)+2
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t K = (n * 3) / 2 + 3;
    idx_t vmax = (K * 3) / 2 + 3;
    unsigned char *used = (unsigned char *)malloc((size_t)vmax + 1);
    if (!used) return (seq_t)0;
    memset(used, 0, (size_t)vmax + 1);
    idx_t res = 0;
    for (idx_t k = 1; k <= K; ++k) {
        idx_t c = (k * 2) / 3;
        idx_t v;
        if (c > 0 && !used[c]) v = c;
        else v = (k * 3) / 2;
        used[v] = 1;
        if (v == n) { res = k; break; }
    }
    free(used);
    return (seq_t)res;
}
