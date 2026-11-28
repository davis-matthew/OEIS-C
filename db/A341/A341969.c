/*
 * A341969  Irregular triangle read by rows in which row n lists the sequence
 *          of widths, each contiguous sequence of identical widths w in
 *          A249223 replaced by a single entry of w, in the symmetric
 *          representation of sigma(n).
 * https://oeis.org/A341969
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(2*A060831(N-1) - (N-1) + e) = T(N,e), where T(N,e) = S(N,e)
 *            for e <= s and S(N,2s-e) for e > s, with S(N,.) the
 *            run-compressed row N of A249223 (partial alternating sums of
 *            A237048(N,j)) and s = A001227(N)
 * Range:     u8 n <= 92, u16 n <= 92, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: partial, pass, 92 terms through n = 92 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned long long A001227_cnt(unsigned long long k)
{
    while (k % 2 == 0) k /= 2;
    unsigned long long c = 0;
    for (unsigned long long d = 1; d * d <= k; d += 2) {
        if (k % d == 0) {
            c++;
            if (d * d != k) c++;
        }
    }
    return c;
}

seq_t a(idx_t n)
{
    unsigned long long pos = (unsigned long long)n;
    unsigned long long N = 1;
    for (;;) {
        unsigned long long len = 2 * A001227_cnt(N) - 1;
        if (pos <= len) break;
        pos -= len;
        N++;
    }
    /* compress row N of A249223 into runs */
    long long runs[128];
    int m = 0;
    long long s = 0;
    long long last = 0;
    int have = 0;
    for (unsigned long long j = 1; j * (j + 1) / 2 <= N; j++) {
        unsigned long long st = j * (j + 1) / 2;
        if ((N - st) % j == 0) {
            if (j & 1) s++; else s--;
        }
        if (!have || s != last) {
            if (m < 128) runs[m++] = s;
            last = s;
            have = 1;
        }
    }
    unsigned long long e = pos;
    unsigned long long idx = (e <= (unsigned long long)m) ? e : 2 * (unsigned long long)m - e;
    if (idx < 1) idx = 1;
    return (seq_t)runs[idx - 1];
}
