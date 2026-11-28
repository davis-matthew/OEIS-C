/*
 * A180075  If A015910(m) is a power of 2, append log_2(A015910(m)) to the
 *          sequence.
 * https://oeis.org/A180075
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = log_2(A015910(m)) for the n-th m >= 1 where A015910(m) =
 *            2^m mod m is a power of 2 (search over m)
 * Range:     u8 n <= 88, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 88 (2026-11-21)
 * Helpers:   powmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/powmod.h"

static seq_t A015910_a(idx_t n)
{
    if (n == 0) return 0;
    return powmod((seq_t)2, (uint64_t)n, (seq_t)n);
}

seq_t a(idx_t n)
{
    static idx_t cm = 0;     /* last m examined */
    static idx_t cn = 0;     /* number of terms found up to cm */
    static seq_t clast = 0;  /* last term found */
    if (n == 0) return 0;
    if (n == cn) return clast;
    if (n < cn) { cm = 0; cn = 0; clast = 0; }
    while (cn < n) {
        cm++;
        seq_t v = A015910_a(cm);
        if (v > 0 && (v & (v - 1)) == 0) {
            seq_t k = 0;
            while (v > 1) { v >>= 1; k++; }
            clast = k;
            cn++;
        }
    }
    return clast;
}
