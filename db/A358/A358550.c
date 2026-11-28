/*
 * A358550  Depth of the ordered rooted tree with binary encoding A014486(n).
 * https://oeis.org/A358550
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + (maximum nesting height of the Dyck word
 *            A014486(n-1)); computed by unranking the (n-1)-th Dyck word via
 *            ballot-path counts
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A358550_R 104

static uint64_t A358550_W[A358550_R][A358550_R + 2];
static bool A358550_init = false;

static uint64_t A358550_sadd(uint64_t x, uint64_t y)
{
    uint64_t s = x + y;
    if (s < x) s = UINT64_MAX;
    return s;
}

static void A358550_setup(void)
{
    int r, h;
    for (r = 0; r < A358550_R; r++)
        for (h = 0; h < A358550_R + 2; h++)
            A358550_W[r][h] = 0;
    A358550_W[0][0] = 1;
    for (r = 1; r < A358550_R; r++) {
        for (h = 0; h <= A358550_R; h++) {
            uint64_t v = A358550_W[r - 1][h + 1];
            if (h > 0) v = A358550_sadd(v, A358550_W[r - 1][h - 1]);
            A358550_W[r][h] = v;
        }
    }
    A358550_init = true;
}

seq_t a(idx_t n)
{
    if (!A358550_init) A358550_setup();
    uint64_t m = (uint64_t)n - 1;
    int k = 0;
    while (k < 50) {
        uint64_t c = A358550_W[2 * k][0];
        if (m < c) break;
        m -= c;
        k++;
    }
    int len = 2 * k;
    int h = 0, maxh = 0, pos;
    for (pos = 0; pos < len; pos++) {
        int r = len - pos - 1;
        if (h > 0) {
            uint64_t cnt = A358550_W[r][h - 1];
            if (m < cnt) {
                h--;
                continue;
            }
            m -= cnt;
        }
        h++;
        if (h > maxh) maxh = h;
    }
    return (seq_t)(maxh + 1);
}
