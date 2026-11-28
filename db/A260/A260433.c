/*
 * A260433  Permutation of natural numbers: a(1) = 1, a(A257803(1+n)) =
 *          2*a(n), a(A257804(n)) = 1 + 2*a(n), where A257803 and A257804 give
 *          the positions of odd and even terms in A233271, the infinite trunk
 *          of inverted binary beanstalk.
 * https://oeis.org/A260433
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n > 1, with b = A233271 (b(0)=0, b(k+1) =
 *            b(k)+1+zeros(b(k))): if b(n) is even, a(n) = 1 + 2*a(E) where E
 *            = number of even terms among b(0..n-1); if b(n) is odd, a(n) =
 *            2*a(O-1) where O = number of odd terms among b(1..n)
 * Range:     u8 n <= 55, u16 n <= 8763, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A260433_c = NULL;
static idx_t A260433_cap = 0;
static idx_t A260433_k = 0;      /* last computed position */
static uint64_t A260433_b = 0;   /* b(k) */
static idx_t A260433_ev = 0;     /* even terms among b(0..k) */
static idx_t A260433_od = 0;     /* odd terms among b(0..k) */

seq_t a(idx_t n)
{
    if (A260433_c == NULL)
    {
        A260433_cap = 1024;
        A260433_c = mem_new(seq_t, A260433_cap);
        A260433_c[1] = 1;
        A260433_k = 1;
        A260433_b = 1;
        A260433_ev = 1;
        A260433_od = 1;
    }
    if (n >= A260433_cap)
    {
        idx_t nc = A260433_cap;
        while (nc <= n)
            nc *= 2;
        A260433_c = mem_resize(seq_t, A260433_c, nc);
        A260433_cap = nc;
    }
    while (A260433_k < n)
    {
        uint64_t t = A260433_b, zeros = 0;
        while (t)
        {
            if ((t & 1) == 0)
                zeros++;
            t >>= 1;
        }
        A260433_b = A260433_b + 1 + zeros;
        A260433_k++;
        seq_t v;
        if ((A260433_b & 1) == 0)
        {
            v = (seq_t)1 + (A260433_c[A260433_ev] << 1);
            A260433_ev++;
        }
        else
        {
            A260433_od++;
            v = A260433_c[A260433_od - 1] << 1;
        }
        A260433_c[A260433_k] = v;
    }
    return A260433_c[n];
}
