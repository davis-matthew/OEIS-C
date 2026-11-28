/*
 * A289152  Ordinal transform of A003434.
 * https://oeis.org/A289152
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = #{k <= n : A003434(k) = A003434(n)}, with A003434(1) = 0
 *            and A003434(k) = A003434(phi(k)) + 1; computed by a totient
 *            sieve
 * Range:     u8 n <= 719, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    if (n < 1) return 0;
    size_t N = (size_t)n;
    uint64_t *phi = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    unsigned *d = (unsigned *)malloc((N + 1) * sizeof(unsigned));
    unsigned *cnt = (unsigned *)calloc(80, sizeof(unsigned));
    if (!phi || !d || !cnt) { free(phi); free(d); free(cnt); return 0; }
    for (size_t i = 0; i <= N; i++) phi[i] = i;
    for (size_t i = 2; i <= N; i++) {
        if (phi[i] == i) {
            for (size_t j = i; j <= N; j += i) phi[j] -= phi[j] / i;
        }
    }
    d[0] = 0;
    if (N >= 1) d[1] = 0;
    for (size_t k = 2; k <= N; k++) d[k] = d[phi[k]] + 1;
    unsigned target = d[N];
    unsigned long long c = 0;
    for (size_t k = 1; k <= N; k++) if (d[k] == target) c++;
    free(phi); free(d); free(cnt);
    return (seq_t)c;
}
