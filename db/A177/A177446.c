/*
 * A177446  Triangle read by rows: A000012 * A177444 * the diagonalized
 *          variant of A120562.
 * https://oeis.org/A177446
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = A120562(c) * #{k in {2c, 2c+1, 2c+3} : k <= r}, i.e.
 *            (A000012*A177444*diag(A120562)) with n = r(r+1)/2 + c; A120562:
 *            a(0)=a(1)=1, a(2n)=a(n), a(2n+1)=a(n)+a(n-1)
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 90 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A120562_val(idx_t c)
{
    if (c < 2) return (seq_t)1;
    seq_t *t = mem_new(seq_t, (size_t)(c + 1));
    t[0] = (seq_t)1;
    t[1] = (seq_t)1;
    for (idx_t i = 2; i <= c; ++i) {
        idx_t k = i >> 1;
        if ((i & 1) == 0) t[i] = t[k];
        else t[i] = t[k] + t[k - 1];
    }
    seq_t v = t[c];
    mem_free(t);
    return v;
}

seq_t a(idx_t n)
{
    /* largest r with r(r+1)/2 <= n */
    idx_t lo = 0, hi = 6000000000ULL;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        unsigned __int128 tri = ((unsigned __int128)mid * (mid + 1)) / 2;
        if (tri <= n) lo = mid; else hi = mid - 1;
    }
    idx_t r = lo;
    idx_t c = n - (idx_t)(((unsigned __int128)r * (r + 1)) / 2);

    idx_t base = 2 * c;
    int cnt = 0;
    if (r >= base) cnt++;
    if (r >= base + 1) cnt++;
    if (r >= base + 3) cnt++;
    if (cnt == 0) return (seq_t)0;
    return (seq_t)cnt * A120562_val(c);
}
