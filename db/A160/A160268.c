/*
 * A160268  Odd numbers k for which A006694( (k-1)/2 ) < A006694(
 *          (A000265(3k+1)-1)/2 ).
 * https://oeis.org/A160268
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over odd k; a(n) = n-th odd k with A006694((k-1)/2) <
 *            A006694((A000265(3k+1)-1)/2), where A006694((m-1)/2) = number of
 *            cyclotomic cosets of 2 mod m (excluding 0)
 * Range:     u8 n <= 36, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

static uint64_t A160268_cosets(uint64_t m) {
    if (m <= 1) return 0;
    bool *vis = (bool *)calloc((size_t)m, sizeof(bool));
    uint64_t count = 0;
    for (uint64_t i = 1; i < m; i++) {
        if (!vis[i]) {
            count++;
            uint64_t c = i;
            do {
                vis[c] = true;
                c = (c * 2) % m;
            } while (!vis[c]);
        }
    }
    free(vis);
    return count;
}

static uint64_t *A160268_terms = 0;
static uint64_t A160268_cnt = 0, A160268_cap = 0;
static uint64_t A160268_next = 1;

seq_t a(idx_t n) {
    while (A160268_cnt < (uint64_t)n) {
        uint64_t k = A160268_next;
        A160268_next += 2;
        uint64_t t = 3 * k + 1;
        while ((t & 1) == 0) t >>= 1;
        if (A160268_cosets(k) < A160268_cosets(t)) {
            if (A160268_cnt == A160268_cap) {
                A160268_cap = A160268_cap ? A160268_cap * 2 : 64;
                A160268_terms = (uint64_t *)realloc(A160268_terms, A160268_cap * sizeof(uint64_t));
            }
            A160268_terms[A160268_cnt++] = k;
        }
    }
    return (seq_t)A160268_terms[n - 1];
}
