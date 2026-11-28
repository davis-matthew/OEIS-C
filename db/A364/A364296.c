/*
 * A364296  Odd numbers k for which A292943(k) == A292944(k).
 * https://oeis.org/A364296
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search over odd k: a(n) = n-th odd k with A292943(k) ==
 *            A292944(k), where A292943(1) = 0, A292943(k) =
 *            2*A292943(A252463(k)) + [k == 3 (mod 6)]; A292943 is computed by
 *            a sieve, keeping the low 64 bits plus a flag for any higher bit
 * Range:     u8 n <= 6, u16 n <= 6, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static unsigned a364296_msb(uint64_t n)
{
    unsigned p = 0;
    while (n >>= 1) ++p;
    return p;
}

static uint64_t a364296_A292944(uint64_t n)
{
    if (n <= 1) return 0;
    unsigned m = a364296_msb(n);
    uint64_t temp = n & ~((uint64_t)1 << m);
    if (temp == 0) return 0;
    unsigned s = a364296_msb(temp);
    uint64_t r = 0;
    for (unsigned i = 0; i < m; ++i) {
        if (((n >> i) & 1u) == 0) continue;
        if (i == s) r |= ((uint64_t)1 << i);
        else if (((n >> (i + 1)) & 1u) == 0) r |= ((uint64_t)1 << i);
    }
    return r;
}

static uint64_t *a364296_terms = 0;
static size_t a364296_cnt = 0;
static uint64_t a364296_limit = 0;

static void a364296_search(uint64_t L)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *pp = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint64_t *val = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    unsigned char *big = (unsigned char *)calloc((size_t)L + 1, 1);
    uint64_t *terms = (uint64_t *)malloc(sizeof(uint64_t) * 64);
    size_t cnt = 0, cap = 64;
    uint64_t last = 0, i, j;
    for (i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
            pp[i] = (uint32_t)last;
            last = i;
        }
    }
    val[1] = 0;
    big[1] = 0;
    /* k = 1: A292943(1) = 0 = A292944(1) */
    terms[cnt++] = 1;
    for (i = 2; i <= L; i++) {
        uint64_t st;
        if ((i & 1) == 0) st = i >> 1;
        else {
            uint64_t m = i;
            st = 1;
            while (m > 1) {
                uint32_t p = spf[m];
                m /= p;
                st *= pp[p];
            }
        }
        big[i] = (unsigned char)(big[st] || (val[st] >> 63));
        val[i] = (val[st] << 1) + ((i % 6 == 3) ? 1 : 0);
        if ((i & 1) && !big[i] && val[i] == a364296_A292944(i)) {
            if (cnt == cap) {
                cap *= 2;
                terms = (uint64_t *)realloc(terms, sizeof(uint64_t) * cap);
            }
            terms[cnt++] = i;
        }
    }
    free(spf);
    free(pp);
    free(val);
    free(big);
    if (a364296_terms) free(a364296_terms);
    a364296_terms = terms;
    a364296_cnt = cnt;
    a364296_limit = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (a364296_limit == 0) a364296_search((uint64_t)1 << 21);
    while ((uint64_t)n > a364296_cnt && a364296_limit < ((uint64_t)1 << 23))
        a364296_search(a364296_limit * 2);
    if ((uint64_t)n > a364296_cnt) return (seq_t)0;
    return (seq_t)a364296_terms[n - 1];
}
