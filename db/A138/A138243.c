/*
 * A138243  Triangle read by rows: Row products give A027642.
 * https://oeis.org/A138243
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = prime(k) if prime(k)-1 divides n (n=1 or n even >0),
 *            else 1; a(m) is T(r,k) for the row r with r(r+1)/2 <= m (von
 *            Staudt-Clausen)
 * Range:     u8 n <= 5150, u16 n <= 5150, u32 n <= 5150, u64 n <= 5150,
 *            u128 n <= 5150, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t m)
{
    idx_t r = 0;
    /* find row r: r(r+1)/2 <= m < (r+1)(r+2)/2 */
    {
        idx_t lo = 0, hi = 6000000000ULL;
        while (lo < hi) {
            idx_t mid = lo + (hi - lo + 1) / 2;
            if (mid * (mid + 1) / 2 <= m) lo = mid; else hi = mid - 1;
        }
        r = lo;
    }
    idx_t k = m - r * (r + 1) / 2 + 1;   /* column, 1-based: prime(k) */
    if (r == 0) return (seq_t)1;
    if (r > 1 && (r & 1)) return (seq_t)1;

    idx_t limit = r + 1;
    unsigned char *comp = (unsigned char *)calloc((size_t)limit + 1, 1);
    if (!comp) return (seq_t)1;
    idx_t cnt = 0, p = 0;
    for (idx_t i = 2; i <= limit; i++) {
        if (!comp[i]) {
            cnt++;
            if (cnt == k) { p = i; break; }
            for (idx_t j = i * i; j <= limit; j += i) comp[j] = 1;
        }
    }
    free(comp);
    if (p == 0) return (seq_t)1;
    if (r % (p - 1) == 0) return (seq_t)p;
    return (seq_t)1;
}
