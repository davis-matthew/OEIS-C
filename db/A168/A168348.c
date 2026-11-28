/*
 * A168348  Primes which are the sum of two consecutive single or isolated
 *          numbers.
 * https://oeis.org/A168348
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime of the form A167706(k)+A167706(k+1); computed
 *            by a sieve (A167706 = isolated primes and averages of twin prime
 *            pairs)
 * Range:     u8 n <= 10, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A168348_cache = NULL;
static size_t A168348_len = 0;

static void A168348_build(uint64_t B)
{
    uint64_t L = 2 * B + 4;
    uint8_t *comp = (uint8_t *)calloc((size_t)L + 1, 1);
    if (!comp) return;
    comp[0] = 1; comp[1] = 1;
    for (uint64_t i = 2; i * i <= L; i++)
        if (!comp[i])
            for (uint64_t j = i * i; j <= L; j += i) comp[j] = 1;

    size_t cap = 1024, len = 0;
    uint64_t *res = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!res) { free(comp); return; }
    uint64_t prev = 0;
    for (uint64_t m = 2; m <= B; m++) {
        bool in = false;
        if (!comp[m]) {
            bool twin = (m > 2 && !comp[m - 2]) || !comp[m + 2];
            in = !twin;
        } else if (m > 2 && !comp[m - 1] && !comp[m + 1]) {
            in = true;
        }
        if (!in) continue;
        if (prev) {
            uint64_t s = prev + m;
            if (!comp[s]) {
                if (len == cap) {
                    cap <<= 1;
                    uint64_t *t = (uint64_t *)realloc(res, cap * sizeof(uint64_t));
                    if (!t) { free(res); free(comp); return; }
                    res = t;
                }
                res[len++] = s;
            }
        }
        prev = m;
    }
    free(comp);
    free(A168348_cache);
    A168348_cache = res;
    A168348_len = len;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t B = 1000;
    while (A168348_len < (size_t)n) {
        size_t before = A168348_len;
        A168348_build(B);
        if (A168348_len >= (size_t)n) break;
        if (A168348_len == before && !A168348_cache) return (seq_t)0;
        B <<= 1;
    }
    return (seq_t)A168348_cache[n - 1];
}
