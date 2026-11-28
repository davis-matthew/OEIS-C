/*
 * A179752  Maximum depth of parenthesizations encoded by A014486, or
 *          correspondingly, maximum height for the equivalent general trees.
 * https://oeis.org/A179752
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = maximum nesting depth of the n-th Dyck word of A014486
 *            (a(0)=0); computed by unranking the word (ordered by binary
 *            value) and tracking its maximum height
 * Range:     u8 n <= 2055, u16 n <= 2055, u32 n <= 2055, u64 n <= 2055,
 *            u128 n <= 2055, big any n
 * Validated: full, pass, 2056 terms through n = 2055 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define DW_MAXLEN 130
#define DW_CAP (((uint64_t)1) << 63)

static uint64_t dw_W[DW_MAXLEN + 1][DW_MAXLEN + 2];
static int dw_init = 0;

static uint64_t dw_sat_add(uint64_t x, uint64_t y)
{
    uint64_t s = x + y;
    if (s > DW_CAP || s < x) return DW_CAP;
    return s;
}

static void dw_build(void)
{
    int rem, h;
    for (h = 0; h <= DW_MAXLEN + 1; h++) dw_W[0][h] = (h == 0) ? 1 : 0;
    for (rem = 1; rem <= DW_MAXLEN; rem++) {
        for (h = 0; h <= DW_MAXLEN; h++) {
            uint64_t v = dw_W[rem - 1][h + 1];
            if (h > 0) v = dw_sat_add(v, dw_W[rem - 1][h - 1]);
            dw_W[rem][h] = v;
        }
        dw_W[rem][DW_MAXLEN + 1] = 0;
    }
    dw_init = 1;
}

seq_t a(idx_t n)
{
    uint64_t m;
    int k, len, pos, h, maxh;
    if (!dw_init) dw_build();
    if (n == 0) return (seq_t)0;
    m = (uint64_t)n - 1;
    for (k = 1; k * 2 <= DW_MAXLEN; k++) {
        uint64_t c = dw_W[2 * k][0];
        if (m < c) break;
        m -= c;
    }
    len = 2 * k;
    h = 0;
    maxh = 0;
    for (pos = 0; pos < len; pos++) {
        int rem = len - pos - 1;
        if (h > 0) {
            uint64_t c = dw_W[rem][h - 1];
            if (m < c) {
                h--;
                continue;
            }
            m -= c;
        }
        h++;
        if (h > maxh) maxh = h;
    }
    return (seq_t)maxh;
}
