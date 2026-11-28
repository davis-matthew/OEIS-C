/*
 * A186779  Solutions n of the equation A064380(n)-A000010(n)=3 in integers
 *          n>=2.
 * https://oeis.org/A186779
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th integer m>=2 with A064380(m) - A000010(m) = 3; found
 *            by search, with A064380 counted by recursion on valuations
 * Range:     u8 n <= 8, u16 n <= 300, u32 n <= 300, u64 n <= 300,
 *            u128 n <= 300, big any n
 * Validated: full, pass, 300 terms through n = 300 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    idx_t p[16];
    idx_t e[16];
    int c;
} A186779_fac;

static idx_t A186779_G(const A186779_fac *f, idx_t N, int i)
{
    if (N == 0) return 0;
    if (i >= f->c) return N;
    idx_t p = f->p[i];
    idx_t e = f->e[i];
    idx_t total = 0;
    idx_t pw = 1;
    idx_t j = 0;
    while (pw <= N) {
        if ((j & e) == 0) {
            idx_t q = N / pw;
            total += A186779_G(f, q, i + 1) - A186779_G(f, q / p, i + 1);
        }
        pw *= p;
        ++j;
    }
    return total;
}

static bool A186779_test(idx_t n)
{
    A186779_fac f;
    f.c = 0;
    idx_t tmp = n;
    idx_t phi = 1;
    for (idx_t d = 2; d * d <= tmp; ++d) {
        if (tmp % d == 0) {
            idx_t e = 0;
            phi *= (d - 1);
            while (tmp % d == 0) {
                ++e;
                tmp /= d;
                if (e > 1) phi *= d;
            }
            f.p[f.c] = d;
            f.e[f.c] = e;
            ++f.c;
        }
    }
    if (tmp > 1) {
        f.p[f.c] = tmp;
        f.e[f.c] = 1;
        ++f.c;
        phi *= (tmp - 1);
    }
    idx_t A = A186779_G(&f, n - 1, 0);
    return A == phi + 3;
}

seq_t a(idx_t n)
{
    static idx_t *terms = 0;
    static size_t count = 0, cap = 0;
    static idx_t next = 2;
    while (count < (size_t)n) {
        if (A186779_test(next)) {
            if (count == cap) {
                cap = cap ? cap * 2 : 256;
                terms = (idx_t *)realloc(terms, cap * sizeof(idx_t));
            }
            terms[count++] = next;
        }
        ++next;
    }
    return (seq_t)terms[n - 1];
}
