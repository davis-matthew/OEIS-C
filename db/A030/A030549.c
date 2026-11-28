/*
 * A030549  Position of n-th 0 in A030548.
 * https://oeis.org/A030549
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in the base-6 concatenation
 *            1,2,3,... (A030548); found by locating the digit-length block,
 *            then binary search on the count of zeros up to m
 * Range:     u8 n <= 28, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* zeros in base-6 representations of all L-digit numbers from 6^(L-1) up to m inclusive */
static seq_t A030549_zcount(seq_t m, int L, int *own)
{
    unsigned char d[260];
    int zc[262];
    seq_t t = m;
    for (int i = L - 1; i >= 0; --i) {
        d[i] = (unsigned char)(t % 6);
        t /= 6;
    }
    zc[0] = 0;
    for (int i = 0; i < L; ++i) zc[i + 1] = zc[i] + (d[i] == 0 ? 1 : 0);
    *own = zc[L];
    seq_t total = 0;
    seq_t pw = 1;
    for (int i = L - 1; i >= 0; --i) {
        int r = L - 1 - i;
        seq_t free_z = r ? (seq_t)r * (pw / 6) : (seq_t)0;
        int lo = (i == 0) ? 1 : 0;
        int cnt = (int)d[i] - lo;
        if (cnt > 0) {
            total += (seq_t)cnt * (pw * (seq_t)zc[i] + free_z);
            if (lo == 0) total += pw;
        }
        pw *= 6;
    }
    total += (seq_t)zc[L];
    return total;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t k = (seq_t)n;
    int L = 1;
    seq_t power = 1;      /* 6^(L-1) */
    seq_t cum = 0;        /* digits before this block */
    for (;;) {
        seq_t zb = (L >= 2) ? (seq_t)(L - 1) * 5 * (power / 6) : (seq_t)0;
        if (k <= zb) break;
        k -= zb;
        cum += (seq_t)5 * power * (seq_t)L;
        ++L;
        power *= 6;
    }
    seq_t lo = power, hi = power * 6 - 1;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        int own;
        seq_t z = A030549_zcount(mid, L, &own);
        if (z >= k) hi = mid; else lo = mid + 1;
    }
    seq_t m = lo;
    int own;
    seq_t z = A030549_zcount(m, L, &own);
    seq_t before = z - (seq_t)own;
    seq_t j = k - before;   /* j-th zero within m, 1-based */

    unsigned char d[260];
    seq_t t = m;
    for (int i = L - 1; i >= 0; --i) {
        d[i] = (unsigned char)(t % 6);
        t /= 6;
    }
    int pos = 0;
    seq_t seen = 0;
    for (int i = 0; i < L; ++i) {
        if (d[i] == 0) {
            ++seen;
            if (seen == j) { pos = i; break; }
        }
    }
    return cum + (m - power) * (seq_t)L + (seq_t)(pos + 1);
}
