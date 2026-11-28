/*
 * A165273  Partial sums of A165271.
 * https://oeis.org/A165273
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A165271(k), where A165271(k) = number of
 *            subsets of the 14 areas {3,3,6,6,6,6,9,12,12,12,12,12,21,24}
 *            summing to 3k; a(n)=16384 for n>=48
 * Range:     u8 n <= 7, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>

static seq_t A165273_cum[49];
static bool A165273_init = false;

seq_t a(idx_t n)
{
    static const int areas[14] = {
        3, 3, 6, 6, 6, 6, 9,
        12, 12, 12, 12, 12,
        21, 24
    };

    if (!A165273_init) {
        seq_t cnt[145];
        for (int i = 0; i < 145; ++i) cnt[i] = 0;
        for (size_t mask = 0; mask < ((size_t)1 << 14); ++mask) {
            int sum = 0;
            for (int i = 0; i < 14; ++i) {
                if (mask & ((size_t)1 << i)) sum += areas[i];
            }
            ++cnt[sum];
        }
        seq_t run = 0;
        for (int k = 0; k <= 48; ++k) {
            run += cnt[3 * k];
            A165273_cum[k] = run;
        }
        A165273_init = true;
    }

    if (n >= (idx_t)48) return A165273_cum[48];
    return A165273_cum[(size_t)n];
}
