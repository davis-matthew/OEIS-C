/*
 * A298212  Smallest n such that A060645(a(n)) = 0 (mod n), i.e.,
 *          x=A023039(a(n)) and y=A060645(a(n)) is the fundamental solution of
 *          the Pell equation x^2 - 5*(n*y)^2 = 1.
 * https://oeis.org/A298212
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest k >= 1 with A060645(k) == 0 (mod n), where
 *            A060645(0) = 0, A060645(1) = 4, A060645(k) = 18*A060645(k-1) -
 *            A060645(k-2); found by a search that tracks the recurrence mod n
 * Range:     u8 n <= 514, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t prev = 0;
    uint64_t cur = 4 % m;
    uint64_t k = 1;
    while (cur != 0) {
        uint64_t next = (18 * cur + (m - prev)) % m;
        prev = cur;
        cur = next;
        k++;
    }
    return (seq_t)k;
}
