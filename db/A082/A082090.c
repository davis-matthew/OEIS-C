/*
 * A082090  Length of iteration sequence if function A056239, a
 *          pseudo-logarithm is iterated and started at n. Fixed point equals
 *          zero for all initial values.
 * https://oeis.org/A082090
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + a(A056239(n)) for n > 1 with a(0) = 1, i.e. the
 *            number of terms in n, A056239(n), A056239(A056239(n)), ... down
 *            to 0 (the first term n counts)
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t A082090_lim = 0;
static uint32_t *A082090_pi = NULL;

static void A082090_ensure(idx_t limit)
{
    if (limit <= A082090_lim)
        return;
    size_t L = (size_t)limit;
    unsigned char *comp = (unsigned char *)calloc(L + 1, 1);
    uint32_t *tab = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    if (!comp || !tab) {
        free(comp);
        free(tab);
        return;
    }
    for (size_t i = 2; i * i <= L; ++i) {
        if (!comp[i]) {
            for (size_t j = i * i; j <= L; j += i)
                comp[j] = 1;
        }
    }
    uint32_t c = 0;
    for (size_t i = 2; i <= L; ++i) {
        if (!comp[i])
            ++c;
        tab[i] = c;   /* number of primes <= i */
    }
    free(comp);
    free(A082090_pi);
    A082090_pi = tab;
    A082090_lim = limit;
}

/* A056239 step: sum of prime-index * exponent */
static idx_t A082090_step(idx_t m)
{
    idx_t sum = 0;
    idx_t t = m;
    for (idx_t p = 2; p * p <= t; ++p) {
        if (t % p != 0)
            continue;
        idx_t e = 0;
        while (t % p == 0) {
            t /= p;
            ++e;
        }
        sum += (idx_t)A082090_pi[p] * e;
    }
    if (t > 1)
        sum += (idx_t)A082090_pi[t];
    return sum;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    A082090_ensure(n);
    seq_t count = 1;
    idx_t m = n;
    while (m > 0) {
        m = A082090_step(m);
        ++count;
    }
    return count;
}
