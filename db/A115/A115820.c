/*
 * A115820  Sequence A115819 in binary.
 * https://oeis.org/A115820
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007088(A115819(n+1)), where A115819 lists the integers m
 *            with (4*m) XOR (15*m) = 19*m, i.e. (4*m) AND (15*m) = 0. The
 *            code finds them by a cached search
 * Range:     u8 n <= 1, u16 n <= 5, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A115820_MAX 200000

static uint64_t A115820_cache[A115820_MAX];
static size_t A115820_count = 0;
static uint64_t A115820_next = 0;

static void A115820_ensure(size_t need)
{
    while (A115820_count < need && A115820_count < A115820_MAX) {
        uint64_t m = A115820_next++;
        if (((m * 4ULL) ^ (m * 15ULL)) == m * 19ULL) {
            A115820_cache[A115820_count++] = m;
        }
    }
}

seq_t a(idx_t n)
{
    size_t k = (size_t)n;
    if (k >= A115820_MAX)
        return (seq_t)0;
    A115820_ensure(k + 1);
    uint64_t x = A115820_cache[k];
    seq_t result = 0;
    seq_t p = 1;
    while (x > 0) {
        if (x & 1ULL)
            result += p;
        x >>= 1;
        p *= 10;
    }
    return result;
}
