/*
 * A268670  a(n) = A006068(A268669(n)).
 * https://oeis.org/A268670
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A006068(A268669(n)); A268669 removes all factors (X+1)
 *            over GF(2) from n, A006068 is the inverse Gray code
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A006068_a(seq_t n)
{
    seq_t result = n;
    seq_t shifted = n;
    while (shifted > 0) {
        shifted >>= 1;
        result ^= shifted;
    }
    return result;
}

static seq_t A268669_a(seq_t m)
{
    for (;;)
    {
        seq_t tmp = m;
        unsigned parity = 0;
        while (tmp)
        {
            parity ^= (unsigned)(tmp & 1);
            tmp >>= 1;
        }
        if (parity)
            return m;

        seq_t q = 0;
        seq_t prevq = 0;
        unsigned i = 0;
        seq_t work = m;
        while (work)
        {
            seq_t cur = work & 1;
            seq_t qbit = (i == 0) ? cur : (cur ^ prevq);
            if (qbit)
                q |= ((seq_t)1 << i);
            prevq = qbit;
            work >>= 1;
            ++i;
        }
        if (i > 0)
            q &= ~(((seq_t)1 << (i - 1)));
        m = q;
    }
}

seq_t a(idx_t n)
{
    return A006068_a(A268669_a((seq_t)n));
}
