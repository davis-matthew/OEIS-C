/*
 * A120856  Records in A034694.
 * https://oeis.org/A120856
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record value of A034694 (smallest prime == 1 mod m),
 *            found by scanning m = 1, 2, 3, ... and keeping each new maximum
 * Range:     u8 n <= 8, u16 n <= 27, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

#define REC_MAX 4096

static uint64_t rec_vals[REC_MAX];
static size_t rec_count = 0;
static uint64_t scan_m = 0;      /* last m scanned */
static uint64_t cur_max = 0;

static void advance_one_record(void)
{
    while (1) {
        uint64_t m = ++scan_m;
        uint64_t k = 1;
        bool beaten = false;
        /* if a prime <= cur_max exists in m*k+1, m cannot be a new record */
        while (m * k + 1 <= cur_max) {
            if (is_prime_u64(m * k + 1)) { beaten = true; break; }
            ++k;
        }
        if (beaten) continue;
        while (!is_prime_u64(m * k + 1)) ++k;
        uint64_t p = m * k + 1;
        if (p > cur_max) {
            cur_max = p;
            rec_vals[rec_count++] = p;
            return;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > REC_MAX) return 0;
    while (rec_count < (size_t)n)
        advance_one_record();
    return (seq_t)rec_vals[(size_t)n - 1];
}
