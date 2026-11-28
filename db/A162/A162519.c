/*
 * A162519  Characteristic function of magic numbers A018226: 0 if n is a
 *          magic number else 1.
 * https://oeis.org/A162519
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, nonn
 * Formula:   a(n) = 0 if n is a magic number (2, 8, 20, 28, 50, 82, 126),
 *            else 1
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>

seq_t a(idx_t n)
{
    static const idx_t magic[] = {2ULL, 8ULL, 20ULL, 28ULL, 50ULL, 82ULL, 126ULL};
    const size_t len = sizeof(magic) / sizeof(magic[0]);
    size_t i;
    for (i = 0; i < len; i++) {
        if (n == magic[i]) return (seq_t)0;
    }
    return (seq_t)1;
}
