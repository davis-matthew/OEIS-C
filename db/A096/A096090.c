/*
 * A096090  Index of the first occurrence of n in A096089, or 0 if n never
 *          appears.
 * https://oeis.org/A096090
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = least k with A096089(k) = n (0 if none); computed by
 *            searching digit multisets by length, with A096089(k) =
 *            floor(f(k)/g(k))
 * Range:     u8 n <= 7, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A096090_L;
static uint64_t A096090_n;
static uint64_t A096090_best;
static bool A096090_found;
static int A096090_cnt[10];
static uint64_t A096090_p10[20];

static void A096090_leaf(void)
{
    /* smallest number with this multiset, no leading zero */
    int s = 1;
    while (s <= 9 && A096090_cnt[s] == 0) s++;
    if (s > 9) return;
    uint64_t k = (uint64_t)s;
    int c[10];
    for (int i = 0; i < 10; i++) c[i] = A096090_cnt[i];
    c[s]--;
    for (int d = 0; d <= 9; d++)
        for (int i = 0; i < c[d]; i++) k = k * 10 + (uint64_t)d;
    if (!A096090_found || k < A096090_best) {
        A096090_best = k;
        A096090_found = true;
    }
}

static void A096090_rec(int d, int left, int placed, uint64_t f, uint64_t g)
{
    if (d == 9) {
        uint64_t f2 = f, g2 = g;
        for (int i = 0; i < left; i++) {
            f2 += 9 * A096090_p10[placed + i];
            g2 = g2 * 10 + 9;
        }
        A096090_cnt[9] = left;
        if (g2 > 0 && f2 / g2 == A096090_n) A096090_leaf();
        return;
    }
    uint64_t f2 = f, g2 = g;
    for (int c = 0; c <= left; c++) {
        A096090_cnt[d] = c;
        A096090_rec(d + 1, left - c, placed + c, f2, g2);
        if (c < left) {
            f2 += (uint64_t)d * A096090_p10[placed + c];
            g2 = g2 * 10 + (uint64_t)d;
        }
    }
    A096090_cnt[d] = 0;
}

seq_t a(idx_t n)
{
    /* n = 9 or leading digit 9: never occurs */
    idx_t t = n;
    while (t >= 10) t /= 10;
    if (t == 9) return (seq_t)0;

    A096090_p10[0] = 1;
    for (int i = 1; i < 20; i++) A096090_p10[i] = A096090_p10[i - 1] * 10;

    A096090_n = (uint64_t)n;
    for (int L = 1; L <= 19; L++) {
        A096090_L = L;
        A096090_found = false;
        A096090_best = 0;
        A096090_rec(0, L, 0, 0, 0);
        if (A096090_found) return (seq_t)A096090_best;
    }
    return (seq_t)0;
}
