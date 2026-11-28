/*
 * A371409  Irregular triangle T(n,k) read by rows: row n lists the positions
 *          of right parentheses in the properly nested string of parentheses
 *          encoded by A063171(n).
 * https://oeis.org/A371409
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = position of the j-th right parenthesis (j = 0-based
 *            offset within its row) in the word A063171(r), where row r is
 *            found by flattening rows (row lengths = half the string length);
 *            computed by Dyck-word unranking
 * Range:     u8 n <= 15521, u16 n <= 15521, u32 n <= 15521, u64 n <= 15521,
 *            u128 n <= 15521, big any n
 * Validated: full, pass, 15521 terms through n = 15521 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned long long A371409_ways[70][72];
static int A371409_init = 0;

static void A371409_setup(void)
{
    int r, b;
    if (A371409_init) return;
    for (r = 0; r < 70; ++r)
        for (b = 0; b < 72; ++b)
            A371409_ways[r][b] = 0;
    A371409_ways[0][0] = 1;
    for (r = 1; r < 70; ++r) {
        for (b = 0; b < 71; ++b) {
            unsigned long long v = A371409_ways[r - 1][b + 1];
            if (b > 0) v += A371409_ways[r - 1][b - 1];
            A371409_ways[r][b] = v;
        }
    }
    A371409_init = 1;
}

seq_t a(idx_t n)
{
    unsigned long long m, cum = 0, w, blk, j;
    unsigned k = 1, len, pos;
    int bal = 0;
    unsigned long long zeros = 0;
    A371409_setup();
    if (n == 0) return 0;
    m = (unsigned long long)(n - 1);
    for (;;) {
        unsigned long long cat = A371409_ways[2 * k][0];
        blk = cat * k;
        if (m - cum < blk || k >= 33) break;
        cum += blk;
        ++k;
    }
    m -= cum;
    w = m / k;
    j = m % k;
    len = 2 * k;
    for (pos = 0; pos < len; ++pos) {
        unsigned rem = len - pos;
        unsigned long long cnt0 = 0;
        if (bal > 0) cnt0 = A371409_ways[rem - 1][bal - 1];
        if (w < cnt0) {
            bal -= 1;
            if (zeros == j) return (seq_t)(pos + 1);
            ++zeros;
        } else {
            w -= cnt0;
            bal += 1;
        }
    }
    return 0;
}
