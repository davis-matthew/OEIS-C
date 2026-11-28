/*
 * A230721  Odd sorting numbers, cf. A003071.
 * https://oeis.org/A230721
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003071(A230709(n+1)); A230709 = numbers that are even or
 *            have even binary popcount (scan), A003071(m) = 1 - 2^e_t +
 *            Sum_{k=1..t} (e_k + k - 1)*2^e_k, m = 2^e_1+...+2^e_t, e_1 > ...
 *            > e_t
 * Range:     u8 n <= 39, u16 n <= 4223, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A230721_parity_even(uint64_t x)
{
    int p = 0;
    while (x) { x &= (x - 1); p ^= 1; }
    return p == 0;
}

static seq_t A230721_sorting(uint64_t m)
{
    if (m == 0) return 0;
    seq_t result = 1;
    int k = 0;
    int last = 0;
    for (int i = 63; i >= 0; i--) {
        if ((m >> i) & 1) {
            k++;
            last = i;
            result += (seq_t)(i + k - 1) * ((seq_t)1 << i);
        }
    }
    result -= ((seq_t)1 << last);
    return result;
}

seq_t a(idx_t n)
{
    uint64_t target = (uint64_t)n + 1;
    uint64_t count = 0;
    uint64_t cur = 0;
    for (;;) {
        if ((cur & 1) == 0 || A230721_parity_even(cur)) {
            count++;
            if (count == target) break;
        }
        cur++;
    }
    return A230721_sorting(cur);
}
