/*
 * A135542  Guy Steele's sequence GS(6,4) (see A135416).
 * https://oeis.org/A135542
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A135533(3*2^floor(log_2(n)) - 1 - n), where A135533(m) =
 *            Sum_{k=0..floor(log_2 m)} 2^popcount(m mod 2^k)
 * Range:     u8 n <= 255, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A135533_floor_log2(idx_t n)
{
    idx_t r = 0;
    while (n >>= 1) ++r;
    return r;
}

static idx_t A135533_popcnt(idx_t v)
{
    idx_t c = 0;
    while (v) {
        v &= v - 1;
        ++c;
    }
    return c;
}

static seq_t A135533_a(idx_t n)
{
    idx_t logn = A135533_floor_log2(n);
    seq_t sum = (seq_t)0;
    for (idx_t k = 0; k <= logn; ++k) {
        idx_t mask = ((idx_t)1 << k) - (idx_t)1;
        idx_t pc = A135533_popcnt(n & mask);
        sum += ((seq_t)1 << pc);
    }
    return sum;
}

seq_t a(idx_t n)
{
    idx_t L = A135533_floor_log2(n);
    idx_t m = (((idx_t)3) << L) - 1 - n;
    return A135533_a(m);
}
