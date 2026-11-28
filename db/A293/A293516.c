/*
 * A293516  a(n) = phi(n) - 2*phi(phi(n)), where phi = Euler totient function,
 *          A000010.
 * https://oeis.org/A293516
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = phi(n) - 2*phi(phi(n))
 * Range:     i8 n <= 127, i16 n <= 32767, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-20)
 * Helpers:   totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient.h"

seq_t a(idx_t n)
{
    seq_t phi_n = totient(n);
    seq_t phi_phi_n = totient((idx_t)phi_n);
    return phi_n - (seq_t)2 * phi_phi_n;
}
