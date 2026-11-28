/*
 * A109418  Primes not in A109416.
 * https://oeis.org/A109418
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th prime not in A109416; computed by simulating the
 *            rows of A109416 (row r takes the next r primes == 1 mod 4 if r
 *            odd, == 3 mod 4 if r even) and collecting the primes skipped
 * Range:     u8 n <= 24, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t   *arr = NULL;
    static size_t   len = 0, cap = 0;
    static uint64_t cand = 1;          /* last integer examined */
    static uint64_t row = 1;           /* current row of A109416 */
    static uint64_t need = 1;          /* primes still needed in row */

    while (len < (size_t)n) {
        ++cand;
        if (!is_prime_u64(cand)) continue;
        uint64_t residue = (row & 1U) ? 1U : 3U;
        if ((cand & 3U) == residue) {
            if (--need == 0) {
                ++row;
                need = row;
            }
        } else {
            if (len >= cap) {
                size_t nc = cap ? cap * 2 : 64;
                arr = mem_resize(seq_t, arr, nc);
                cap = nc;
            }
            arr[len++] = (seq_t)cand;
        }
    }
    return arr[(size_t)(n - 1)];
}
