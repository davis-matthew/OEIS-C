/*
 * A118105  Greatest common divisor of n and the terms in A118103 whose
 *          difference is n.
 * https://oeis.org/A118105
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(n, A118103(m)) where m = Sum_{k<n} A118103(k);
 *            A118103(0)=1, A118103(i) = A118103(i-1) + d_i, d_i = n-th block
 *            value, each k repeated A118103(k) times. Computed by simulation
 * Range:     u8 n <= 8, u16 n <= 38, u32 n <= 944, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *arr = mem_new(seq_t, (size_t)n + 2);
    arr[0] = (seq_t)1;
    seq_t v = (seq_t)1;
    idx_t d = 0;
    seq_t rem = arr[0];
    idx_t idx = 1;
    /* phase 1: fill arr[0..n] */
    for (; idx <= n; ++idx) {
        v += (seq_t)d;
        arr[idx] = v;
        rem--;
        if (rem == 0) {
            d++;
            rem = arr[d];
        }
    }
    seq_t ms = (seq_t)0;
    for (idx_t k = 0; k < n; ++k)
        ms += arr[k];
    idx_t m = (idx_t)ms;
    seq_t res;
    if (m <= n) {
        res = arr[m];
    } else {
        for (; idx <= m; ++idx) {
            v += (seq_t)d;
            rem--;
            if (rem == 0) {
                d++;
                if (d <= n)
                    rem = arr[d];
                else
                    rem = (seq_t)1;
            }
        }
        res = v;
    }
    seq_t r = gcd((seq_t)n, res);
    mem_free(arr);
    return r;
}
