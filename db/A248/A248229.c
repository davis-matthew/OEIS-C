/*
 * A248229  Numbers k such that A248227(k+1) = A248227(k) + 1.
 * https://oeis.org/A248229
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th k with A248227(k+1) = A248227(k) + 1; found by a
 *            search, tracking A248227 incrementally with a running tail sum
 *            of 1/h^4
 * Range:     u8 n <= 176, u16 n <= 500, u32 n <= 500, u64 n <= 500,
 *            u128 n <= 500, big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static idx_t *A248229_terms = NULL;
static size_t A248229_cnt = 0, A248229_cap = 0;
static idx_t A248229_m = 0;
static idx_t A248229_prev = 0;
static idx_t A248229_ck = 0;
static long double A248229_tail = 0;
static bool A248229_init = false;

static idx_t A248229_adv(idx_t idx)
{
    long double c = (long double)idx;
    long double thr = 1.0L / (c * c * c);
    while (A248229_tail >= thr) {
        ++A248229_ck;
        long double h = (long double)A248229_ck;
        A248229_tail -= 1.0L / (h * h * h * h);
    }
    return A248229_ck;
}

seq_t a(idx_t n)
{
    if (!A248229_init) {
        A248229_tail = 1.0823232337111381915160036965411679L; /* zeta(4) */
        A248229_cap = 1024;
        A248229_terms = (idx_t *)malloc(A248229_cap * sizeof(idx_t));
        A248229_m = 1;
        A248229_prev = A248229_adv(1);
        A248229_init = true;
    }
    while (A248229_cnt < (size_t)n) {
        idx_t nx = A248229_adv(A248229_m + 1);
        if (nx != A248229_prev) {
            if (A248229_cnt == A248229_cap) {
                A248229_cap *= 2;
                A248229_terms = (idx_t *)realloc(A248229_terms, A248229_cap * sizeof(idx_t));
            }
            A248229_terms[A248229_cnt++] = A248229_m;
        }
        A248229_prev = nx;
        A248229_m++;
    }
    return (seq_t)A248229_terms[n - 1];
}
