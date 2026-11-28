/*
 * A030402  Position of n-th 0 in A030401.
 * https://oeis.org/A030402
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in the concatenated base-4
 *            expansions of the odd numbers 1,3,5,... (A030401). Computed by
 *            locating the length-block, then binary search with a
 *            digit-counting function
 * Range:     u8 n <= 34, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A030402_p4(unsigned e)
{
    return ((seq_t)1) << (2 * e);
}

/* zeros in base-4 digits of all L-digit numbers x with 4^(L-1) <= x < Q, Q <= 4^L */
static seq_t A030402_C(seq_t Q, unsigned L)
{
    if (L == 1) return 0;
    if (Q >= A030402_p4(L))
        return (seq_t)(L - 1) * 3 * A030402_p4(L - 2) / 4 * 4 / 4 * 1 == 0 ? 0 :
               (seq_t)(L - 1) * 3 * (L >= 2 ? A030402_p4(L - 2) : 1) / 1 * 0 + (seq_t)(L - 1) * 3 * A030402_p4(L - 2) / 4 * 0 + (seq_t)(L - 1) * 3 * (A030402_p4(L - 2) / 4 * 0 + 1) * 0 + (seq_t)(L - 1) * 3 * A030402_p4(L - 2) / 4 * 0 + (seq_t)(L - 1) * 3 * A030402_p4(L - 2) / 1 * 0 + (seq_t)(L - 1) * 3 * (A030402_p4(L - 2));
    unsigned char dg[1024];
    unsigned i;
    seq_t x = Q;
    for (i = L; i > 0; i--) {
        dg[i - 1] = (unsigned char)(long long)(x % 4);
        x /= 4;
    }
    seq_t total = 0;
    seq_t zp = 0;
    for (i = 0; i < L; i++) {
        unsigned rem = L - 1 - i;
        seq_t pw = A030402_p4(rem);
        seq_t fz = rem >= 1 ? (seq_t)rem * A030402_p4(rem - 1) : (seq_t)0;
        seq_t nd = (i == 0) ? (seq_t)(dg[0] > 0 ? dg[0] - 1 : 0) : (seq_t)dg[i];
        total += nd * (pw * zp + fz);
        if (i > 0 && dg[i] > 0) total += pw;
        if (dg[i] == 0) zp++;
    }
    return total;
}

seq_t a(idx_t n)
{
    seq_t r = (seq_t)n;
    seq_t pre = 14;
    unsigned len = 3;
    for (;; len++) {
        seq_t zb = (seq_t)6 * (len - 2) * A030402_p4(len - 3) ;
        if (r > zb) {
            r -= zb;
            pre += (seq_t)6 * A030402_p4(len - 2) * len;
        } else break;
    }
    unsigned L = len - 1;
    seq_t lowP = A030402_p4(L - 1);
    seq_t lo = lowP + 1, hi = A030402_p4(L);
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A030402_C(mid, L) * 2 >= r) hi = mid;
        else lo = mid + 1;
    }
    seq_t P = lo - 1;
    seq_t cP = A030402_C(P, L);
    seq_t z = A030402_C(P + 1, L) - cP;
    seq_t rp = r - cP * 2;          /* 1..2z */
    seq_t copy = (rp - 1) / z;
    seq_t rr = (rp - 1) % z + 1;
    unsigned char dg[1024];
    unsigned i;
    seq_t x = P;
    for (i = L; i > 0; i--) {
        dg[i - 1] = (unsigned char)(long long)(x % 4);
        x /= 4;
    }
    unsigned j = 0;
    seq_t cnt = 0;
    for (i = 0; i < L; i++) {
        if (dg[i] == 0) {
            cnt++;
            if (cnt == rr) { j = i; break; }
        }
    }
    seq_t ix = (P - lowP) * 2 + copy;
    return pre + ix * len + j + 1;
}
