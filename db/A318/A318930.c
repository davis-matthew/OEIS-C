/*
 * A318930  RUNS transform of A279620.
 * https://oeis.org/A318930
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(2k-1) = 1; a(2k) = 2 if A279620(k) = 1, else 1 (run lengths of
 *            A279620, the fixed point of 1->122, 2->12)
 * Range:     u8 n <= 107, u16 n <= 107, u32 n <= 107, u64 n <= 107,
 *            u128 n <= 107, big any n
 * Validated: partial, pass, 107 terms through n = 107 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A279620_lenX[64];
static idx_t A279620_lenY[64];
static int A279620_max_level = -1;

static void A279620_ensure_lengths(idx_t need)
{
    if (A279620_max_level < 0) {
        A279620_max_level = 0;
        A279620_lenX[0] = 1;
        A279620_lenY[0] = 1;
    }
    while (A279620_lenX[A279620_max_level] < need) {
        int cur = A279620_max_level;
        A279620_lenX[cur + 1] = A279620_lenX[cur] + 2 * A279620_lenY[cur];
        A279620_lenY[cur + 1] = A279620_lenX[cur] + A279620_lenY[cur];
        A279620_max_level = cur + 1;
    }
}

static int A279620_get_symbol(idx_t pos, int level, int symbol)
{
    while (level > 0) {
        idx_t l1 = A279620_lenX[level - 1];
        idx_t l2 = A279620_lenY[level - 1];
        if (pos < l1) {
            symbol = 1;
        } else {
            pos -= l1;
            if (symbol == 1 && pos >= l2) pos -= l2;
            symbol = 2;
        }
        level--;
    }
    return symbol;
}

static int A279620_a(idx_t n)
{
    idx_t pos = n - 1;
    A279620_ensure_lengths(pos + 1);
    return A279620_get_symbol(pos, A279620_max_level, 1);
}

seq_t a(idx_t n)
{
    if (n & 1) return (seq_t)1;
    idx_t k = n / 2;
    return (seq_t)(A279620_a(k) == 1 ? 2 : 1);
}
