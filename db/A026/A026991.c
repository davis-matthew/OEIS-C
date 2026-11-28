/*
 * A026991  Self-convolution of array T given by A026692.
 * https://oeis.org/A026991
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)*T(n,n-k), where T is the triangle
 *            A026692 (T(n,0)=T(n,n)=1; T(n,k)=T(n-1,k-1)+T(n-1,k), plus
 *            T(n-2,k-1) when k or n-k is 2h, 1<=h<=floor(n/4)); a(0)=1,
 *            a(1)=2, a(2)=6
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t len = N + 1U;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    seq_t result = (seq_t)0;
    size_t r, k;

    for (r = 0; r <= N; ++r) {
        cur[0] = (seq_t)1;
        cur[r] = (seq_t)1;
        if (r >= 2U) {
            size_t limit = 2U * (r / 4U);
            for (k = 1U; k < r; ++k) {
                bool inc = false;
                size_t m = r - k;
                if ((k & 1U) == 0U && k >= 2U && k <= limit)
                    inc = true;
                if ((m & 1U) == 0U && m >= 2U && m <= limit)
                    inc = true;
                cur[k] = p1[k - 1U] + p1[k];
                if (inc)
                    cur[k] += p2[k - 1U];
            }
        }
        if (r == N) {
            for (k = 0U; k <= N; ++k)
                result += cur[k] * cur[N - k];
            break;
        }
        {
            seq_t *t = p2;
            p2 = p1;
            p1 = cur;
            cur = t;
        }
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return result;
}
