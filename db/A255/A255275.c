/*
 * A255275  Number of odd terms in f^n, where f = (1/x+1+x)*(1/y+1+y)-y/x.
 * https://oeis.org/A255275
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = product of A255276(r) over the maximal runs of 1's
 *            (length r) in binary n (Run Length Transform of A255276);
 *            a(0)=1. A255276(n) = 8a(n-1) - 16a(n-2) - 24a(n-3) + 145a(n-4) -
 *            236a(n-5) + 164a(n-6) - 24a(n-7) - 32a(n-8), with a(0..7) = 1,
 *            8, 28, 128, 480, 2008, 7776, 31672
 * Range:     u8 n <= 14, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A255275_MAXR 65

static seq_t *A255275_tab = NULL;

static void A255275_init(void)
{
    if (A255275_tab != NULL) return;
    seq_t *t = mem_new(seq_t, A255275_MAXR + 1);
    t[0] = 1; t[1] = 8; t[2] = 28; t[3] = 128;
    t[4] = 480; t[5] = 2008; t[6] = 7776; t[7] = 31672;
    for (int i = 8; i <= A255275_MAXR; ++i) {
        seq_t pos = (seq_t)8 * t[i-1] + (seq_t)145 * t[i-4]
                  + (seq_t)164 * t[i-6];
        seq_t neg = (seq_t)16 * t[i-2] + (seq_t)24 * t[i-3]
                  + (seq_t)236 * t[i-5] + (seq_t)24 * t[i-7]
                  + (seq_t)32 * t[i-8];
        t[i] = pos - neg;
    }
    A255275_tab = t;
}

seq_t a(idx_t n)
{
    A255275_init();
    seq_t result = 1;
    int run = 0;
    for (int i = 0; i < 64; ++i) {
        if ((n >> i) & 1) {
            ++run;
        } else {
            if (run > 0) result = result * A255275_tab[run];
            run = 0;
        }
    }
    if (run > 0) result = result * A255275_tab[run];
    return result;
}
