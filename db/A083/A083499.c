/*
 * A083499  a(n) = A083498(n)/n.
 * https://oeis.org/A083499
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn, fini, full
 * Formula:   a(n) = A083498(n)/n, where A083498(1) = 2 and A083498(n) is the
 *            smallest multiple of n greater than n with no digit in common
 *            with A083498(n-1); computed by direct search
 * Range:     u8 n <= 47, u16 n <= 129, u32 n <= 129, u64 n <= 129,
 *            u128 n <= 129, big any n
 * Validated: partial, pass, 129 terms through n = 129 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A083498_cache[130];
static uint16_t A083498_masks[130];
static int A083498_done = 0;   /* highest index computed */

static uint16_t A083498_digit_mask(seq_t val)
{
    uint16_t mask = 0;
    while (val != 0) {
        int d = (int)(val % 10);
        mask |= (uint16_t)(1u << d);
        val /= 10;
    }
    return mask;
}

static seq_t A083498_a(idx_t n)
{
    if (n == 0 || n > 129) return 0;
    while ((idx_t)A083498_done < n) {
        int k = A083498_done + 1;
        if (k == 1) {
            A083498_cache[1] = (seq_t)2;
            A083498_masks[1] = (uint16_t)(1u << 2);
        } else {
            uint16_t pm = A083498_masks[k - 1];
            seq_t m = (seq_t)k * 2;
            while (1) {
                uint16_t mm = A083498_digit_mask(m);
                if ((mm & pm) == 0) {
                    A083498_cache[k] = m;
                    A083498_masks[k] = mm;
                    break;
                }
                m += (seq_t)k;
            }
        }
        A083498_done = k;
    }
    return A083498_cache[n];
}

seq_t a(idx_t n)
{
    if (n == 0 || n > 129) return 0;
    return A083498_a(n) / (seq_t)n;
}
