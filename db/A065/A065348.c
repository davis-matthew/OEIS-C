/*
 * A065348  Positions of zeros in A065345.
 * https://oeis.org/A065348
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with (k+1)(k+2)(k+3) dividing binomial(2k,k),
 *            i.e. A065345(k)=0; found by a scan using Legendre exponents
 * Range:     u8 n <= 161, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A065348_vm(uint64_t x, uint64_t p)
{
    uint64_t e = 0;
    while (x % p == 0) { x /= p; e++; }
    return e;
}

/* does prime p's power in m=(k+1)(k+2)(k+3) divide binomial(2k,k)? */
static int A065348_primeok(uint64_t k, uint64_t p)
{
    uint64_t e = A065348_vm(k + 1, p) + A065348_vm(k + 2, p) + A065348_vm(k + 3, p);
    uint64_t v = 0;
    uint64_t pw = p;
    while (pw <= 2 * k) {
        v += (2 * k) / pw - 2 * (k / pw);
        if (pw > UINT64_MAX / p) break;
        pw *= p;
    }
    return v >= e;
}

static int A065348_zero(uint64_t k)
{
    for (uint64_t j = 1; j <= 3; j++) {
        uint64_t x = k + j;
        for (uint64_t p = 2; p * p <= x; p++) {
            if (x % p == 0) {
                if (!A065348_primeok(k, p)) return 0;
                while (x % p == 0) x /= p;
            }
        }
        if (x > 1 && !A065348_primeok(k, x)) return 0;
    }
    return 1;
}

seq_t a(idx_t n)
{
    static uint64_t *found = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t next_k = 1;

    while (cnt < (size_t)n) {
        if (A065348_zero(next_k)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                found = (uint64_t *)realloc(found, cap * sizeof(uint64_t));
                if (found == NULL) abort();
            }
            found[cnt++] = next_k;
        }
        next_k++;
    }
    return (seq_t)found[n - 1];
}
