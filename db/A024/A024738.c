/*
 * A024738  a(n) = s(n+3)/3, where s is A024737.
 * https://oeis.org/A024738
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n+3)/3, where s(n) = Sum_{i=1..floor((n+1)/4)}
 *            s(2*i-1)*s(n-2*i+1), s(1)=3, s(2)=s(3)=1
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 20, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A024738_c = NULL;   /* A024738_c[m] = s(m)/3 for m >= 4 */
static size_t A024738_len = 0;    /* entries 0..len-1 valid (indices >= 4 computed) */

static seq_t A024738_small(size_t m)
{
    return (m == 1) ? (seq_t)3 : (seq_t)1;
}

static void A024738_extend(size_t N)
{
    if (N + 1 <= A024738_len)
        return;
    size_t start = A024738_len < 4 ? 4 : A024738_len;
    A024738_c = mem_resize(seq_t, A024738_c, N + 1);
    if (A024738_c == NULL)
        abort();
    for (size_t m = start; m <= N; ++m) {
        seq_t sum = 0;
        size_t lim = (m + 1) / 4;
        for (size_t i = 1; i <= lim; ++i) {
            size_t j = 2 * i - 1;
            size_t k = m - j;
            int js = (j <= 3), ks = (k <= 3);
            if (js && ks)
                sum += (A024738_small(j) * A024738_small(k)) / 3;
            else if (js)
                sum += A024738_small(j) * A024738_c[k];
            else if (ks)
                sum += A024738_small(k) * A024738_c[j];
            else
                sum += (seq_t)3 * A024738_c[j] * A024738_c[k];
        }
        A024738_c[m] = sum;
    }
    A024738_len = N + 1;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n + 3;
    A024738_extend(N);
    return A024738_c[N];
}
