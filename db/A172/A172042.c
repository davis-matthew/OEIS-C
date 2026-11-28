/*
 * A172042  a(n) = A000010(A083553(n)).
 * https://oeis.org/A172042
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A000010(A083553(n)) = phi((prime(n)-1)*(prime(n+1)-1))
 * Range:     u8 n <= 10, u16 n <= 75, u32 n <= 8953, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static uint32_t A172042_prime(uint64_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz = 0, cap = 0;
    static uint32_t cand = 3;
    if (sz == 0) {
        cap = 64;
        pr = (uint32_t *)malloc(cap * sizeof(uint32_t));
        if (!pr) abort();
        pr[sz++] = 2;
    }
    while (sz < (size_t)k) {
        uint32_t p = cand;
        bool ok = true;
        for (size_t i = 0; i < sz; ++i) {
            uint64_t q = pr[i];
            if (q * q > p) break;
            if (p % q == 0) { ok = false; break; }
        }
        cand += 2;
        if (!ok) continue;
        if (sz == cap) {
            cap <<= 1;
            pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[sz++] = p;
    }
    return pr[(size_t)k - 1];
}

/* add prime factorization of m into arrays ps/es (count *c) */
static void A172042_addfac(uint64_t m, uint64_t *ps, int *es, int *c)
{
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            int j;
            for (j = 0; j < *c; j++)
                if (ps[j] == p) { es[j] += e; break; }
            if (j == *c) { ps[*c] = p; es[*c] = e; (*c)++; }
        }
    }
    if (m > 1) {
        int j;
        for (j = 0; j < *c; j++)
            if (ps[j] == m) { es[j] += 1; break; }
        if (j == *c) { ps[*c] = m; es[*c] = 1; (*c)++; }
    }
}

seq_t a(idx_t n)
{
    uint64_t ps[64];
    int es[64];
    int c = 0;
    uint64_t p1 = A172042_prime((uint64_t)n);
    uint64_t p2 = A172042_prime((uint64_t)n + 1);
    A172042_addfac(p1 - 1, ps, es, &c);
    A172042_addfac(p2 - 1, ps, es, &c);
    seq_t result = 1;
    for (int i = 0; i < c; i++) {
        result *= (seq_t)(ps[i] - 1);
        for (int k = 1; k < es[i]; k++)
            result *= (seq_t)ps[i];
    }
    return result;
}
