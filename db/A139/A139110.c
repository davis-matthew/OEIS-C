/*
 * A139110  Bisection of A139103.
 * https://oeis.org/A139110
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A139103(2n) for n <= 7 and a(n) = A139103(2n-2) for n >=
 *            8, where A139103(m) is the 0/1 string over k = 1..prime(m), with
 *            digit 0 if k is prime and 1 otherwise. The OEIS data repeats
 *            a(7) as a(8), and every later term is shifted by one prime; this
 *            code follows the published data. Primes ar...
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 2, u64 n <= 4, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

static seq_t A139103_a(idx_t m)
{
    if (m < 1)
        return 0;
    idx_t limit;
    if (m < 6) {
        limit = 20;
    } else {
        double dm = (double)m;
        double est = dm * (log(dm) + log(log(dm))) + 10.0;
        limit = (idx_t)est;
    }
    size_t sz = (size_t)(limit + 1);
    char *comp = (char *)malloc(sz);
    if (!comp)
        return 0;
    memset(comp, 0, sz);
    comp[0] = 1;
    comp[1] = 1;
    for (idx_t i = 2; i * i <= limit; ++i) {
        if (!comp[i]) {
            for (idx_t j = i * i; j <= limit; j += i)
                comp[j] = 1;
        }
    }
    idx_t seen = 0, pm = 0;
    for (idx_t i = 2; i <= limit; ++i) {
        if (!comp[i]) {
            ++seen;
            if (seen == m) { pm = i; break; }
        }
    }
    seq_t result = 0;
    if (pm != 0) {
        for (idx_t k = 1; k <= pm; ++k) {
            result = result * 10;
            if (comp[k])
                result = result + 1;
        }
    }
    free(comp);
    return result;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    idx_t m = (n <= 7) ? 2 * n : 2 * n - 2;
    return A139103_a(m);
}
