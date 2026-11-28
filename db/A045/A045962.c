/*
 * A045962  Numbers k in A045954 such that 2*k+1 is prime.
 * https://oeis.org/A045962
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k in A045954 (even lucky numbers, sieve) with 2*k+1
 *            prime; computed by sieve + primality test
 * Range:     u8 n <= 20, u16 n <= 1129, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

static bool A045962_isprime(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if (x % 2 == 0 || x % 3 == 0) return false;
    for (uint64_t d = 5; d * d <= x; d += 6) {
        if (x % d == 0 || x % (d + 2) == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    static uint64_t *vals = NULL;
    static size_t vals_len = 0;

    if (n == 0) return 0;
    if ((size_t)n <= vals_len) return (seq_t)vals[n - 1];

    size_t need = (size_t)n;
    size_t m = need * 40;
    if (m < 2000) m = 2000;

    while (1) {
        uint64_t *list = (uint64_t *)malloc(m * sizeof(uint64_t));
        for (size_t i = 0; i < m; ++i) list[i] = 2 * (uint64_t)(i + 1);
        size_t len = m;
        size_t i = 1;
        while (i < len) {
            size_t step = (size_t)list[i];
            if (step > len) break;
            size_t write = step - 1;
            for (size_t read = step; read < len; ++read) {
                if ((read + 1) % step != 0) list[write++] = list[read];
            }
            len = write;
            ++i;
        }
        size_t cnt = 0;
        for (size_t j = 0; j < len; ++j) {
            if (A045962_isprime(2 * list[j] + 1)) list[cnt++] = list[j];
        }
        if (cnt >= need) {
            free(vals);
            vals = list;
            vals_len = cnt;
            break;
        }
        free(list);
        m <<= 1;
    }
    return (seq_t)vals[n - 1];
}
