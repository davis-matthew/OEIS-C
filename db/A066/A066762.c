/*
 * A066762  Duplicate of A066198.
 * https://oeis.org/A066762
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th k such that |phi(k+1)-phi(k)| =
 *            |sigma(k+1)-sigma(k)|; found by a memoized linear search
 * Range:     i8 n <= 8, i16 n <= 20, i32 n <= 20, i64 n <= 20, i128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A066762_phi(idx_t m)
{
    seq_t result = (seq_t)m;
    for (idx_t d = 2; d * d <= m; ++d) {
        if (m % d == 0) {
            while (m % d == 0) m /= d;
            result -= result / (seq_t)d;
        }
    }
    if (m > 1) result -= result / (seq_t)m;
    return result;
}

static seq_t A066762_sigma(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += (seq_t)d;
            idx_t d2 = n / d;
            if (d2 != d) sum += (seq_t)d2;
        }
    }
    return sum;
}

seq_t a(idx_t n)
{
    static seq_t *found = NULL;
    static idx_t sz = 0;
    static idx_t cap = 0;
    static idx_t last_k = 0;
    static seq_t phi_prev = 0, sigma_prev = 0;
    static bool init = false;

    if (!init) {
        init = true;
        cap = 64;
        found = mem_new(seq_t, cap);
        last_k = 1;
        phi_prev = A066762_phi(last_k);
        sigma_prev = A066762_sigma(last_k);
    }

    while (sz < n) {
        idx_t k_next = last_k + 1;
        seq_t phi_next = A066762_phi(k_next);
        seq_t sigma_next = A066762_sigma(k_next);

        seq_t dp = phi_next > phi_prev ? phi_next - phi_prev : phi_prev - phi_next;
        seq_t ds = sigma_next > sigma_prev ? sigma_next - sigma_prev : sigma_prev - sigma_next;

        if (dp == ds) {
            if (sz == cap) {
                cap *= 2;
                found = mem_resize(seq_t, found, cap);
            }
            found[sz++] = (seq_t)last_k;
        }

        phi_prev = phi_next;
        sigma_prev = sigma_next;
        last_k = k_next;
    }

    return found[n - 1];
}
