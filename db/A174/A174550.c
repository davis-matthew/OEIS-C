/*
 * A174550  Run lengths of 2 or larger for consecutive prime numbers in
 *          A006577.
 * https://oeis.org/A174550
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = length of the n-th maximal run (length >= 2) of
 *            consecutive terms of A006577 that are prime; computed by a
 *            sequential scan with a memoized Collatz step count
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint16_t *A174550_steps = 0;
static size_t A174550_cap = 0;
static uint32_t *A174550_runs = 0;
static size_t A174550_nruns = 0, A174550_rcap = 0;
static uint64_t A174550_next = 1;
static uint32_t A174550_cur = 0;

static bool A174550_isp(uint32_t v)
{
    if (v < 2) return false;
    for (uint32_t d = 2; d * d <= v; d++)
        if (v % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    while (A174550_nruns < (size_t)n) {
        uint64_t m = A174550_next++;
        if (m + 1 >= A174550_cap) {
            size_t nc = A174550_cap ? A174550_cap * 2 : 1024;
            A174550_steps = (uint16_t *)realloc(A174550_steps, nc * sizeof(uint16_t));
            A174550_cap = nc;
        }
        uint32_t c = 0;
        if (m == 1) {
            A174550_steps[1] = 0;
        } else {
            uint64_t x = m;
            while (x >= m) {
                if ((x & 1) == 0) x >>= 1; else x = 3 * x + 1;
                c++;
            }
            c += A174550_steps[x];
            A174550_steps[m] = (uint16_t)c;
        }
        if (A174550_isp(c)) {
            A174550_cur++;
        } else {
            if (A174550_cur >= 2) {
                if (A174550_nruns >= A174550_rcap) {
                    size_t nc = A174550_rcap ? A174550_rcap * 2 : 1024;
                    A174550_runs = (uint32_t *)realloc(A174550_runs, nc * sizeof(uint32_t));
                    A174550_rcap = nc;
                }
                A174550_runs[A174550_nruns++] = A174550_cur;
            }
            A174550_cur = 0;
        }
    }
    return (seq_t)A174550_runs[n - 1];
}
