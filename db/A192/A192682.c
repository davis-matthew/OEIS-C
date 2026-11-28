/*
 * A192682  Floor-Sqrt transform of numbers of A078678 (Grand Dyck paths with
 *          no zigzags).
 * https://oeis.org/A192682
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(sqrt(A078678(n))), where A078678(n) = (2*n*A(n-1) +
 *            (n-2)*A(n-2) + 2*(n-4)*A(n-3) - (n-4)*A(n-4))/n, A(0)=1, A(1)=2,
 *            A(2)=4, A(3)=8
 * Range:     u8 n <= 13, u16 n <= 25, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 42 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static unsigned __int128 fsq_isqrt128(unsigned __int128 x)
{
    unsigned __int128 res = 0, bit = 1;
    while (bit <= (x >> 2)) bit <<= 2;
    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

static seq_t fsq_isqrt_seq(seq_t x)
{
    seq_t res = 0, bit = 1;
    while (bit <= (x >> 2)) bit <<= 2;
    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

seq_t a(idx_t n)
{
    static unsigned __int128 *c128 = NULL;
    static idx_t sz128 = 0;
    static seq_t *cs = NULL;
    static idx_t szs = 0;

    if (sizeof(seq_t) <= 8) {
        if (!c128) {
            sz128 = 4;
            c128 = mem_new(unsigned __int128, 4);
            if (!c128) return (seq_t)0;
            c128[0] = 1; c128[1] = 2; c128[2] = 4; c128[3] = 8;
        }
        if (n >= sz128) {
            idx_t old = sz128;
            unsigned __int128 *t = mem_resize(unsigned __int128, c128, n + 1);
            if (!t) return (seq_t)0;
            c128 = t;
            sz128 = n + 1;
            for (idx_t i = old; i <= n; ++i) {
                unsigned __int128 I = (unsigned __int128)i;
                unsigned __int128 num = 2 * I * c128[i-1] + (I - 2) * c128[i-2]
                                      + 2 * (I - 4) * c128[i-3];
                num -= (I - 4) * c128[i-4];
                c128[i] = num / I;
            }
        }
        return (seq_t)fsq_isqrt128(c128[n]);
    } else {
        if (!cs) {
            szs = 4;
            cs = mem_new(seq_t, 4);
            if (!cs) return (seq_t)0;
            cs[0] = 1; cs[1] = 2; cs[2] = 4; cs[3] = 8;
        }
        if (n >= szs) {
            idx_t old = szs;
            seq_t *t = mem_resize(seq_t, cs, n + 1);
            if (!t) return (seq_t)0;
            cs = t;
            szs = n + 1;
            for (idx_t i = old; i <= n; ++i) {
                seq_t I = (seq_t)i;
                seq_t num = (seq_t)2 * I * cs[i-1] + (I - 2) * cs[i-2]
                          + (seq_t)2 * (I - 4) * cs[i-3];
                num -= (I - 4) * cs[i-4];
                cs[i] = num / I;
            }
        }
        return fsq_isqrt_seq(cs[n]);
    }
}
