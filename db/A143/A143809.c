/*
 * A143809  Eigentriangle of the Mobius transform, (A054525).
 * https://oeis.org/A143809
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = mu(n/k)*b(k) if k|n else 0, read by rows (1<=k<=n); b =
 *            A007554: b(1)=1, b(m+1) = Sum_{d|m} mu(m/d)*b(d)
 * Range:     i8 n <= 96, i16 n <= 96, i32 n <= 96, i64 n <= 96, i128 n <= 96,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 96 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static int A143809_mu(uint64_t n) {
    int mu = 1;
    if (n == 1) return 1;
    for (uint64_t d = 2; d * d <= n; d++) {
        if (n % d == 0) {
            n /= d;
            if (n % d == 0) return 0;
            mu = -mu;
        }
    }
    if (n > 1) mu = -mu;
    return mu;
}

static seq_t *A143809_b = NULL;
static idx_t A143809_len = 0; /* b[1..len] valid, stored at index i-1 */
static idx_t A143809_cap = 0;

static seq_t A143809_eig(idx_t n) {
    if (A143809_b == NULL) {
        A143809_cap = 64;
        A143809_b = mem_new(seq_t, A143809_cap);
        A143809_b[0] = 1;
        A143809_len = 1;
    }
    if (n > A143809_cap) {
        idx_t nc = A143809_cap;
        while (nc < n) nc *= 2;
        A143809_b = mem_resize(seq_t, A143809_b, nc);
        for (idx_t i = A143809_cap; i < nc; i++) A143809_b[i] = 0;
        A143809_cap = nc;
    }
    for (idx_t i = A143809_len + 1; i <= n; i++) {
        uint64_t m = (uint64_t)i - 1;
        seq_t r = 0;
        for (uint64_t d = 1; d <= m; d++) {
            if (m % d == 0) {
                int mu = A143809_mu(m / d);
                if (mu != 0) r += (seq_t)mu * A143809_b[d - 1];
            }
        }
        A143809_b[i - 1] = r;
        A143809_len = i;
    }
    return A143809_b[n - 1];
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t c = n - r * (r - 1) / 2;
    if (r % c != 0) return (seq_t)0;
    int mu = A143809_mu(r / c);
    if (mu == 0) return (seq_t)0;
    return (seq_t)mu * A143809_eig(c);
}
