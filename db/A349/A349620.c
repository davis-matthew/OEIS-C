/*
 * A349620  Dirichlet convolution of A003415 with the Dirichlet inverse of
 *          A003958.
 * https://oeis.org/A349620
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A003415(n/d) * A097945(d), A097945(d) =
 *            mu(d)*phi(d); only squarefree d contribute
 * Range:     u8 n <= 127, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t pr[20];
    int ex[20];
    int k = 0;
    idx_t t = n;
    for (idx_t p = 2; p * p <= t; p++) {
        if (t % p == 0) {
            int e = 0;
            while (t % p == 0) { t /= p; e++; }
            pr[k] = p; ex[k] = e; k++;
        }
    }
    if (t > 1) { pr[k] = t; ex[k] = 1; k++; }

    seq_t pos = 0, neg = 0;
    for (unsigned mask = 0; mask < (1u << k); mask++) {
        seq_t phi = 1;
        seq_t m = (seq_t)n;
        int bits = 0;
        int ee[20];
        for (int i = 0; i < k; i++) {
            ee[i] = ex[i];
            if (mask & (1u << i)) {
                phi *= (seq_t)(pr[i] - 1);
                m /= (seq_t)pr[i];
                ee[i]--;
                bits++;
            }
        }
        seq_t der = 0;
        for (int i = 0; i < k; i++) {
            if (ee[i] > 0)
                der += (m / (seq_t)pr[i]) * (seq_t)ee[i];
        }
        seq_t term = der * phi;
        if (bits & 1) neg += term; else pos += term;
    }
    return pos - neg;
}
