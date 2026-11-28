/*
 * A159667  For n >= 1, a(n) = A159666(n)/n.
 * https://oeis.org/A159667
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A159666(n)/n, where A159666(n) = Sum_{k=1..n}
 *            binomial(n,k)*gcd(n,k)*A159666(k-1), A159666(0) = 1; computed as
 *            a(n) = Sum_{k=1..n} [binomial(n,k)/(n/gcd(n,k))] * A159666(k-1),
 *            with A159666(m) = m*a(m) for m >= 1
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 20, u128 n <= 33,
 *            big any n
 * Validated: full, pass, 445 terms through n = 445 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;   /* cache[i] = a(i), i >= 1 */
    static idx_t cap = 0;
    static idx_t last = 0;

    if (n + 1 > cap) {
        idx_t nc = cap ? cap : 16;
        while (nc < n + 1) nc *= 2;
        if (cache == NULL) cache = mem_new(seq_t, nc);
        else cache = mem_resize(seq_t, cache, nc);
        for (idx_t i = cap; i < nc; ++i) cache[i] = 0;
        cap = nc;
    }

    for (idx_t i = last + 1; i <= n; ++i) {
        seq_t sum = 0;
        seq_t binom = 1;
        seq_t N = (seq_t)i;
        for (idx_t k = 1; k <= i; ++k) {
            binom = binom * (seq_t)(i - k + 1) / (seq_t)k;   /* C(i,k) */
            seq_t g = gcd(N, (seq_t)k);
            seq_t c = binom / (N / g);   /* exact: n/gcd(n,k) divides C(n,k) */
            seq_t bk = (k == 1) ? (seq_t)1 : (seq_t)(k - 1) * cache[k - 1];
            sum += c * bk;
        }
        cache[i] = sum;
        last = i;
    }
    return cache[n];
}
