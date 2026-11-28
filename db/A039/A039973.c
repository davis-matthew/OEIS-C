/*
 * A039973  An example of a d-perfect sequence: a(2*n) = 0, a(2*n-1) =
 *          A039965(n).
 * https://oeis.org/A039973
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(2*n) = 0, a(2*n-1) = A039965(n); A039965(n) = ((-1)^(n+1) *
 *            Catalan(n-1)) mod 3
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A039965_a(idx_t n) {
    static seq_t *cat = NULL;
    static size_t cat_cap = 0;
    static idx_t cat_max = 0;

    if (n == 0) return 0;
    idx_t idx = n - 1;

    if (!cat) {
        cat_cap = 1;
        cat = mem_new(seq_t, cat_cap);
        cat[0] = (seq_t)1;
        cat_max = 0;
    }

    if (idx > cat_max) {
        if (cat_cap <= (size_t)idx) {
            size_t new_cap = cat_cap > 0 ? cat_cap : 1;
            while (new_cap <= (size_t)idx) new_cap <<= 1;
            cat = mem_resize(seq_t, cat, new_cap);
            cat_cap = new_cap;
        }
        for (idx_t k = cat_max + 1; k <= idx; ++k) {
            int sum = 0;
            for (idx_t i = 0; i < k; ++i) {
                sum += (int)(long long)cat[i] * (int)(long long)cat[k - 1 - i];
            }
            cat[k] = (seq_t)(sum % 3);
        }
        cat_max = idx;
    }

    int val = (int)(long long)cat[idx];
    if ((n % 2) == 0) {
        if (val != 0) val = 3 - val;
    }
    return (seq_t)val;
}

seq_t a(idx_t n) {
    if (n == 0 || (n % 2) == 0) return (seq_t)0;
    return A039965_a((n + 1) / 2);
}
