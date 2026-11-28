/*
 * A392986  Irregular table T(n,k) where row n lists roots r such that
 *          A001597(n) = r^m for some m > 1.
 * https://oeis.org/A392986
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf, easy
 * Formula:   flatten rows; row for perfect power s>1 with largest exponent m
 *            (s=b^m) lists b^(m/d) for divisors d>1 of m, d descending
 *            (increasing roots); row for s=1 is {1}. Computed by enumerating
 *            perfect powers with a doubling limit
 * Range:     u8 n <= 338, u16 n <= 10183, u32 n <= 10183, u64 n <= 10183,
 *            u128 n <= 10183, big any n
 * Validated: full, pass, 10183 terms through n = 10183 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint64_t v;
    uint64_t b;
    unsigned e;
} a392986_pp;

static int a392986_cmp(const void *x, const void *y) {
    const a392986_pp *p = (const a392986_pp *)x;
    const a392986_pp *q = (const a392986_pp *)y;
    if (p->v < q->v) return -1;
    if (p->v > q->v) return 1;
    if (p->e > q->e) return -1;
    if (p->e < q->e) return 1;
    return 0;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    uint64_t rem = (uint64_t)n - 1;
    for (int sh = 16; sh <= 62; sh += 2) {
        uint64_t L = (uint64_t)1 << sh;
        size_t cap = 1024, cnt = 0;
        a392986_pp *arr = (a392986_pp *)malloc(cap * sizeof(a392986_pp));
        for (uint64_t b = 2; b <= L / b; b++) {
            uint64_t val = b * b;
            for (unsigned e = 2;; e++) {
                if (cnt == cap) {
                    cap *= 2;
                    arr = (a392986_pp *)realloc(arr, cap * sizeof(a392986_pp));
                }
                arr[cnt].v = val;
                arr[cnt].b = b;
                arr[cnt].e = e;
                cnt++;
                if (val > L / b) break;
                val *= b;
            }
        }
        qsort(arr, cnt, sizeof(a392986_pp), a392986_cmp);
        uint64_t r = rem;
        for (size_t i = 0; i < cnt; i++) {
            if (i > 0 && arr[i].v == arr[i - 1].v) continue;
            unsigned m = arr[i].e;
            uint64_t len = 0;
            for (unsigned d = 2; d <= m; d++)
                if (m % d == 0) len++;
            if (r <= len) {
                uint64_t k = r;
                for (unsigned d = m; d >= 2; d--) {
                    if (m % d == 0) {
                        k--;
                        if (k == 0) {
                            uint64_t res = 1;
                            unsigned ex = m / d;
                            for (unsigned t = 0; t < ex; t++) res *= arr[i].b;
                            free(arr);
                            return (seq_t)res;
                        }
                    }
                }
            }
            r -= len;
        }
        free(arr);
    }
    return (seq_t)0;
}
