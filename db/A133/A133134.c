/*
 * A133134  Where records occur in A133048.
 * https://oeis.org/A133134
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index m (m>=0) of the n-th record (strict new maximum) of
 *            A133048(m); found by a linear search, with A133048(m) =
 *            powertrain of reverse(m)
 * Range:     u8 n <= 40, u16 n <= 84, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: full, pass, 88 terms through n = 88 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef unsigned __int128 A133134_u128;

static A133134_u128 A133134_pw(A133134_u128 b, int e)
{
    A133134_u128 r = 1;
    while (e-- > 0) r *= b;
    return r;
}

static A133134_u128 A133134_powerback(uint64_t m)
{
    int d[24];
    int cnt = 0;
    int start = 0;
    if (m == 0) return 0;
    while (m > 0) {
        d[cnt++] = (int)(m % 10);
        m /= 10;
    }
    /* d[0..] is the digits of reverse(m), most significant first;
       leading zeros of the reversal are dropped. */
    while (start < cnt && d[start] == 0) start++;
    A133134_u128 res = 1;
    int i = start;
    while (i < cnt) {
        int b = d[i];
        int e = 1;
        if (i + 1 < cnt) {
            e = d[i + 1];
            i++;
        }
        res *= A133134_pw((A133134_u128)b, e);
        i++;
    }
    return res;
}

seq_t a(idx_t n)
{
    uint64_t m = 0;
    idx_t k = 1;
    A133134_u128 best = A133134_powerback(0);
    while (k < n) {
        m++;
        A133134_u128 v = A133134_powerback(m);
        if (v > best) {
            best = v;
            k++;
        }
    }
    return (seq_t)m;
}
