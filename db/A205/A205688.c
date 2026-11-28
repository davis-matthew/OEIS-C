/*
 * A205688  prime(k)-prime(j), where the pairs (k,j) are given by A205684 and
 *          A205685.
 * https://oeis.org/A205688
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = prime(k)-prime(j) for the n-th pair (k,j), j<k, prime(k)
 *            == prime(j) (mod 5), pairs ordered by k then j (A205684,
 *            A205685); computed by direct enumeration
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static uint32_t *A205688_pr = NULL;
static size_t A205688_sz = 0, A205688_cap = 0;

static void A205688_extend(void)
{
    uint32_t p;
    if (A205688_sz == A205688_cap) {
        A205688_cap = A205688_cap ? A205688_cap * 2 : 64;
        A205688_pr = (uint32_t *)realloc(A205688_pr, A205688_cap * sizeof(uint32_t));
        if (!A205688_pr) abort();
    }
    if (A205688_sz == 0) p = 2;
    else if (A205688_sz == 1) p = 3;
    else {
        p = A205688_pr[A205688_sz - 1] + 2;
        for (;; p += 2) {
            bool ok = true;
            for (size_t i = 0; i < A205688_sz; ++i) {
                uint64_t q = A205688_pr[i];
                if (q * q > p) break;
                if (p % q == 0) { ok = false; break; }
            }
            if (ok) break;
        }
    }
    A205688_pr[A205688_sz++] = p;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t cnt[5] = {0, 0, 0, 0, 0};
    size_t k = 0;
    if (m == 0) return 0;
    for (;; ++k) {
        while (A205688_sz <= k) A205688_extend();
        unsigned r = A205688_pr[k] % 5U;
        uint64_t c = cnt[r];
        if (m <= c) {
            uint64_t t = 0;
            for (size_t j = 0; j < k; ++j) {
                if (A205688_pr[j] % 5U == r) {
                    if (++t == m) {
                        return (seq_t)(A205688_pr[k] - A205688_pr[j]);
                    }
                }
            }
        }
        m -= c;
        cnt[r]++;
    }
}
