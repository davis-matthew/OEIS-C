/*
 * A347962  a(n) = A347961(A276086(n)), where A347961 is Dirichlet convolution
 *          of A342001 with itself.
 * https://oeis.org/A347962
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A347961(A276086(n)); the exponents of m = A276086(n) are
 *            the primorial-base digits of n, so the divisors of m are
 *            enumerated directly from those exponents and a(n) = Sum_{d|m}
 *            A342001(d)*A342001(m/d), where A342001(d) = Sum_{p^v||d}
 *            v*rad(d)/p
 * Range:     u8 n <= 16, u16 n <= 58, u32 n <= 2308, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static const unsigned A347962_pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};

static seq_t A347962_f(const int *e, int k)
{
    seq_t rad = 1;
    for (int i = 0; i < k; ++i)
        if (e[i] > 0) rad *= (seq_t)A347962_pr[i];
    seq_t r = 0;
    for (int i = 0; i < k; ++i)
        if (e[i] > 0)
            r += (seq_t)e[i] * (rad / (seq_t)A347962_pr[i]);
    return r;
}

seq_t a(idx_t n)
{
    int ex[20];
    int k = 0;
    idx_t t = n;
    while (t > 0 && k < 20) {
        idx_t b = (idx_t)A347962_pr[k];
        ex[k] = (int)(t % b);
        t /= b;
        ++k;
    }
    if (k == 0) return (seq_t)0;

    int cur[20], comp[20];
    for (int i = 0; i < k; ++i) cur[i] = 0;

    seq_t total = 0;
    for (;;) {
        for (int i = 0; i < k; ++i) comp[i] = ex[i] - cur[i];
        total += A347962_f(cur, k) * A347962_f(comp, k);

        int i = 0;
        while (i < k) {
            if (cur[i] < ex[i]) { ++cur[i]; break; }
            cur[i] = 0;
            ++i;
        }
        if (i == k) break;
    }
    return total;
}
