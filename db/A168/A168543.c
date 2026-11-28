/*
 * A168543  pi(n-th single or isolated number).
 * https://oeis.org/A168543
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = pi(A167706(n)); A167706 = sorted union of isolated primes
 *            and averages of twin prime pairs. Computed by sieve and a single
 *            scan
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static seq_t scan_terms(idx_t n, idx_t bound, bool *ok)
{
    size_t size = (size_t)bound + 3;
    uint8_t *pr = (uint8_t *)calloc(size, 1);
    *ok = false;
    if (!pr) return (seq_t)0;
    for (size_t i = 2; i < size; ++i) pr[i] = 1;
    for (size_t i = 2; i * i < size; ++i) {
        if (pr[i]) {
            for (size_t j = i * i; j < size; j += i) pr[j] = 0;
        }
    }
    idx_t members = 0;
    idx_t picount = 0;
    seq_t result = (seq_t)0;
    for (size_t x = 2; x <= (size_t)bound; ++x) {
        if (pr[x]) picount++;
        bool member = false;
        if (pr[x]) {
            bool twin = (x > 2 && pr[x - 2]) || pr[x + 2];
            if (!twin) member = true;
        } else if (x >= 4 && pr[x - 1] && pr[x + 1]) {
            member = true;
        }
        if (member) {
            members++;
            if (members == n) {
                result = (seq_t)picount;
                *ok = true;
                break;
            }
        }
    }
    free(pr);
    return result;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t bound = n * 20 + 100;
    while (true) {
        bool ok;
        seq_t r = scan_terms(n, bound, &ok);
        if (ok) return r;
        bound <<= 1;
    }
}
