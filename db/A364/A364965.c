/*
 * A364965  Odd numbers k such that k is a multiple of A243071(k).
 * https://oeis.org/A364965
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th odd k with A243071(k) | k; A243071(1)=0,
 *            A243071(2)=1, A243071(2m)=2*A243071(m),
 *            A243071(2m+1)=1+2*A243071(A064989(2m+1)). Found by a doubling
 *            sieve search
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 10, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static uint64_t *A364965_terms = 0;
static size_t A364965_cnt = 0;
static uint64_t A364965_lim = 0;

static void A364965_build(uint64_t L)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *f = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint64_t *val = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    uint64_t i, j, last = 1;
    size_t cap = 0;
    if (!spf || !f || !val) { free(spf); free(f); free(val); return; }
    free(A364965_terms);
    A364965_terms = 0;
    A364965_cnt = 0;
    for (i = 2; i * i <= L; ++i) {
        if (spf[i] == 0) {
            for (j = i * i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    val[1] = 0;
    for (i = 2; i <= L; ++i) {
        if (spf[i] == 0) {
            f[i] = (uint32_t)last;
            last = i;
        } else {
            f[i] = f[i / spf[i]] * f[spf[i]];
        }
        if (i == 2) val[i] = 1;
        else if ((i & 1) == 0) val[i] = 2 * val[i / 2];
        else {
            val[i] = 1 + 2 * val[f[i]];
            if (val[i] != 0 && i % val[i] == 0) {
                if (A364965_cnt == cap) {
                    cap = cap ? cap * 2 : 64;
                    A364965_terms = (uint64_t *)realloc(A364965_terms, cap * sizeof(uint64_t));
                }
                A364965_terms[A364965_cnt++] = i;
            }
        }
    }
    A364965_lim = L;
    free(spf); free(f); free(val);
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A364965_lim == 0) A364965_build(1ULL << 16);
    while (A364965_cnt < (size_t)n && A364965_lim < (1ULL << 32)) {
        uint64_t before = A364965_lim;
        A364965_build(A364965_lim * 2);
        if (A364965_lim == before) break;
    }
    if ((size_t)n > A364965_cnt) return (seq_t)0;
    return (seq_t)A364965_terms[(size_t)n - 1];
}
