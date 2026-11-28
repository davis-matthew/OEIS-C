/*
 * A182098  Integers n such that n^2 is a term in A182040.
 * https://oeis.org/A182098
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full, base
 * Formula:   a(n) = n-th integer m (ascending) such that m^2 is a 6-digit
 *            number whose digits are three distinct values occurring 1, 2 and
 *            3 times (A182040); found by search over m = 317..999
 * Range:     u8 none, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static unsigned A182098_terms[100];
static unsigned A182098_count = 0;
static bool A182098_built = false;

static void A182098_build(void)
{
    unsigned m;
    for (m = 317; m <= 999; ++m) {
        unsigned sq = m * m;
        int cnt[10];
        int i, ones = 0, twos = 0, threes = 0, other = 0;
        for (i = 0; i < 10; ++i) cnt[i] = 0;
        for (i = 0; i < 6; ++i) { cnt[sq % 10]++; sq /= 10; }
        for (i = 0; i < 10; ++i) {
            if (cnt[i] == 1) ones++;
            else if (cnt[i] == 2) twos++;
            else if (cnt[i] == 3) threes++;
            else if (cnt[i] != 0) other++;
        }
        if (ones == 1 && twos == 1 && threes == 1 && other == 0) {
            if (A182098_count < 100)
                A182098_terms[A182098_count++] = m;
        }
    }
    A182098_built = true;
}

seq_t a(idx_t n)
{
    if (!A182098_built) A182098_build();
    if (n == 0 || n > (idx_t)A182098_count) return 0;
    return (seq_t)A182098_terms[(unsigned)(n - 1)];
}
