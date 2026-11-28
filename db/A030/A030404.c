/*
 * A030404  Position of n-th 2 in A030401.
 * https://oeis.org/A030404
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in A030401 (base-4 digits of
 *            1,3,5,7,... concatenated); computed by block counting and binary
 *            search, not a closed form
 * Range:     u8 n <= 45, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A030404_u;

/* number of digit 2s in base-4 representations of 0..x-1 */
static A030404_u A030404_cnt(A030404_u x)
{
    A030404_u total = 0, pw = 1;
    while (pw <= x) {
        A030404_u high = x / (pw * 4);
        unsigned cur = (unsigned)((x / pw) % 4);
        A030404_u low = x % pw;
        total += high * pw;
        if (cur > 2) total += pw;
        else if (cur == 2) total += low;
        pw *= 4;
    }
    return total;
}

seq_t a(idx_t n)
{
    A030404_u k = (A030404_u)n;
    A030404_u before = 2; /* digits used by block of length 1 (1 and 3) */
    unsigned L = 2;
    A030404_u q0, qhi;
    for (;; ++L) {
        q0 = ((A030404_u)1) << (2 * (L - 2));
        qhi = ((A030404_u)1) << (2 * (L - 1));
        A030404_u T = 2 * (A030404_cnt(qhi) - A030404_cnt(q0));
        if (k <= T) break;
        k -= T;
        before += (qhi - q0) * 2 * L;
    }
    A030404_u base = A030404_cnt(q0);
    /* smallest Q in [q0, qhi-1] with 2*(cnt(Q+1)-base) >= k */
    A030404_u lo = q0, hi = qhi - 1;
    while (lo < hi) {
        A030404_u mid = lo + (hi - lo) / 2;
        if (2 * (A030404_cnt(mid + 1) - base) >= k) hi = mid;
        else lo = mid + 1;
    }
    A030404_u q = lo;
    A030404_u kp = k - 2 * (A030404_cnt(q) - base);
    /* count 2s in q */
    unsigned c2 = 0;
    for (unsigned d = 0; d < L - 1; ++d)
        if (((q >> (2 * d)) & 3) == 2) c2++;
    unsigned second = 0;
    A030404_u j = kp - 1;
    if (j >= c2) { second = 1; j -= c2; }
    A030404_u pos = before + (A030404_u)L * 2 * (q - q0) + (second ? L : 0);
    unsigned idx = 0;
    for (int d = (int)L - 2; d >= 0; --d, ++idx) {
        if (((q >> (2 * d)) & 3) == 2) {
            if (j == 0) break;
            --j;
        }
    }
    pos += idx + 1;
    return (seq_t)pos;
}
