/*
 * A246367  Permutation of natural numbers: a(n) = A005940(A135141(n)).
 * https://oeis.org/A246367
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005940(A135141(n)); A135141(1)=1,
 *            A135141(p_k)=2*A135141(k), A135141(c_k)=2*A135141(k)+1 (p_k =
 *            k-th prime, c_k = k-th composite); A005940(n) = f(n-1,1,1) with
 *            f(0,i,x)=x, f(even m)=f(m/2,i+1,x), f(odd
 *            m)=f((m-1)/2,i,x*prime(i))
 * Range:     u8 n <= 41, u16 n <= 197, u32 n <= 1589, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static size_t s_limit = 0;
static uint64_t *s_b = NULL;

static void s_build(size_t limit) {
    bool *comp = (bool *)calloc(limit + 1, sizeof(bool));
    uint64_t *pi = (uint64_t *)malloc((limit + 1) * sizeof(uint64_t));
    uint64_t *b = (uint64_t *)malloc((limit + 1) * sizeof(uint64_t));
    if (!comp || !pi || !b) { free(comp); free(pi); free(b); return; }
    comp[0] = true;
    if (limit >= 1) comp[1] = true;
    for (size_t p = 2; p * p <= limit; ++p)
        if (!comp[p])
            for (size_t x = p * p; x <= limit; x += p) comp[x] = true;
    pi[0] = 0;
    for (size_t i = 1; i <= limit; ++i) pi[i] = pi[i - 1] + (comp[i] ? 0 : 1);
    b[0] = 0;
    if (limit >= 1) b[1] = 1;
    for (size_t n = 2; n <= limit; ++n) {
        if (!comp[n]) b[n] = 2 * b[pi[n]];
        else b[n] = 2 * b[n - pi[n] - 1] + 1;
    }
    free(comp);
    free(pi);
    free(s_b);
    s_b = b;
    s_limit = limit;
}

static uint64_t s_nth_prime(unsigned k) {
    uint64_t c = 1;
    unsigned cnt = 0;
    while (cnt < k) {
        c++;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d)
            if (c % d == 0) { ok = false; break; }
        if (ok) cnt++;
    }
    return c;
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    if ((size_t)n > s_limit) {
        size_t nl = (size_t)n;
        if (nl < 2 * s_limit) nl = 2 * s_limit;
        if (nl < 1024) nl = 1024;
        s_build(nl);
    }
    uint64_t m = s_b[(size_t)n] - 1;
    seq_t result = 1;
    unsigned i = 1;
    uint64_t pr = 2;
    unsigned have = 1;
    while (m > 0) {
        if (m & 1) {
            if (have != i) { pr = s_nth_prime(i); have = i; }
            result *= (seq_t)pr;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }
    return result;
}
