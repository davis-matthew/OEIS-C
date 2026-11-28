/*
 * A134386  Values of n*d(k)*sopf(k) associated with A134382.
 * https://oeis.org/A134386
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = sigma(A134382(n)), where A134382(n) is the smallest k >
 *            A134382(n-1) with n*d(k)*sopf(k) = sigma(k); computed by an
 *            incremental segmented sieve search
 * Range:     u8 n <= 1, u16 n <= 23, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A134386_MAXN 32
#define A134386_LIMIT 1000000000ULL
#define A134386_B (1u << 18)

static uint64_t A134386_sig[A134386_MAXN + 1];
static int A134386_found = 0;
static uint64_t A134386_next = 2;

static void A134386_scan(int target)
{
    static uint32_t *pr = NULL;
    static size_t pc = 0;
    if (pr == NULL) {
        const uint32_t lim = 31700;
        bool *comp = (bool *)calloc(lim + 1, sizeof(bool));
        pr = (uint32_t *)malloc(4000 * sizeof(uint32_t));
        for (uint32_t i = 2; i <= lim; ++i) {
            if (!comp[i]) {
                pr[pc++] = i;
                for (uint64_t j = (uint64_t)i * i; j <= lim; j += i) comp[j] = true;
            }
        }
        free(comp);
    }
    uint64_t *rem = (uint64_t *)malloc(A134386_B * sizeof(uint64_t));
    uint64_t *dd = (uint64_t *)malloc(A134386_B * sizeof(uint64_t));
    uint64_t *sp = (uint64_t *)malloc(A134386_B * sizeof(uint64_t));
    uint64_t *sg = (uint64_t *)malloc(A134386_B * sizeof(uint64_t));

    while (A134386_found < target && A134386_next <= A134386_LIMIT) {
        uint64_t L = A134386_next;
        uint64_t H = L + A134386_B;
        if (H > A134386_LIMIT + 1) H = A134386_LIMIT + 1;
        size_t len = (size_t)(H - L);
        for (size_t i = 0; i < len; ++i) {
            rem[i] = L + i; dd[i] = 1; sp[i] = 0; sg[i] = 1;
        }
        for (size_t t = 0; t < pc; ++t) {
            uint64_t p = pr[t];
            if (p * p >= H) break;
            uint64_t m = ((L + p - 1) / p) * p;
            for (; m < H; m += p) {
                size_t i = (size_t)(m - L);
                uint64_t x = rem[i], pw = 1, s = 1, e = 0;
                while (x % p == 0) { x /= p; pw *= p; s += pw; ++e; }
                rem[i] = x;
                dd[i] *= (e + 1);
                sp[i] += p;
                sg[i] *= s;
            }
        }
        for (size_t i = 0; i < len; ++i) {
            if (rem[i] > 1) {
                dd[i] *= 2;
                sp[i] += rem[i];
                sg[i] *= (rem[i] + 1);
            }
            if (sp[i] != 0 &&
                (uint64_t)(A134386_found + 1) * dd[i] * sp[i] == sg[i]) {
                A134386_sig[A134386_found + 1] = sg[i];
                ++A134386_found;
                if (A134386_found >= A134386_MAXN) {
                    A134386_next = A134386_LIMIT + 1;
                    break;
                }
            }
        }
        if (A134386_found < A134386_MAXN) A134386_next = H;
        if (A134386_found >= target) break;
    }
    free(rem); free(dd); free(sp); free(sg);
}

seq_t a(idx_t n)
{
    if (n < 1 || n > A134386_MAXN) return (seq_t)0;
    if (A134386_found < (int)n) A134386_scan((int)n);
    if (A134386_found < (int)n) return (seq_t)0;
    return (seq_t)A134386_sig[n];
}
