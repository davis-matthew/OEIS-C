/*
 * A047763  a(n) = A047762(2n+1).
 * https://oeis.org/A047763
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A047762(2n+1); with N=2n+2 and G(z)=1+z*G(z)^3 (G_k =
 *            binomial(3k,k)/(2k+1)), a(n) = [z^N] ( z^2*G(z^2)^2 -
 *            (2+z^2)*G(z^4) - 2*z^2*G(z^4)^2 + 2*(1 + z^2*G(z^8) +
 *            z^6*G(z^8)^2) ) / 4
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 11, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A047763_G(idx_t k)
{
    seq_t c = (seq_t)1;
    for (idx_t i = 1; i <= k; ++i) {
        c = c * ((seq_t)3 * (seq_t)k - (seq_t)i + (seq_t)1);
        c = c / (seq_t)i;
    }
    return c / ((seq_t)2 * (seq_t)k + (seq_t)1);
}

static seq_t A047763_conv(const seq_t *G, idx_t k)
{
    seq_t s = (seq_t)0;
    for (idx_t i = 0; i <= k; ++i) s += G[i] * G[k - i];
    return s;
}

seq_t a(idx_t n)
{
    seq_t *G = mem_new(seq_t, (size_t)n + 1);
    for (idx_t k = 0; k <= n; ++k) G[k] = A047763_G(k);

    seq_t pos = (seq_t)0, neg = (seq_t)0;

    pos += A047763_conv(G, n);

    if (n % 2 == 1) {
        neg += (seq_t)2 * G[(n + 1) / 2];
    } else {
        neg += G[n / 2];
        neg += (seq_t)2 * A047763_conv(G, n / 2);
    }
    if (n % 4 == 0) {
        pos += (seq_t)2 * G[n / 4];
    }
    if (n >= 2 && (n - 2) % 4 == 0) {
        pos += (seq_t)2 * A047763_conv(G, (n - 2) / 4);
    }

    mem_free(G);
    return (pos - neg) / (seq_t)4;
}
