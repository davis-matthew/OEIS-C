/*
 * A345357  Numbers m > 4 such that [m-2..m+2] belong to A327261.
 * https://oeis.org/A345357
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m > 4 such that m-2..m+2 are all in A327261, where
 *            A327261 = numbers > 1 not of the form 2*i*j - A319929(i,j) with
 *            i,j > 1; computed by a sieve with a doubling limit
 * Range:     u8 n <= 1, u16 n <= 4, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: full, pass, 58 terms through n = 58 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static unsigned char *A345357_mark = 0;
static uint64_t A345357_L = 0;

static uint64_t A345357_val(uint64_t n, uint64_t k)
{
    if ((n & 1) == 0) {
        if ((k & 1) == 0) return 2 * n * k;
        return n * (2 * k - 1);
    } else {
        if ((k & 1) == 0) return k * (2 * n - 1);
        return 2 * n * k - n - k + 1;
    }
}

static void A345357_build(uint64_t L)
{
    uint64_t n, k, v;
    if (A345357_mark) free(A345357_mark);
    A345357_mark = (unsigned char *)calloc((size_t)(L + 1), 1);
    A345357_L = L;
    for (n = 2; ; n++) {
        if (A345357_val(n, 2) > L) break;
        for (k = 2; ; k++) {
            v = A345357_val(n, k);
            if (v > L) break;
            A345357_mark[v] = 1;
        }
    }
}

seq_t a(idx_t n)
{
    if (A345357_L == 0) A345357_build(1u << 16);
    for (;;) {
        uint64_t cnt = 0, m;
        for (m = 5; m + 2 <= A345357_L; m++) {
            if (!A345357_mark[m - 2] && !A345357_mark[m - 1] && !A345357_mark[m] &&
                !A345357_mark[m + 1] && !A345357_mark[m + 2]) {
                cnt++;
                if (cnt == (uint64_t)n) return (seq_t)m;
            }
        }
        A345357_build(A345357_L * 2);
    }
}
