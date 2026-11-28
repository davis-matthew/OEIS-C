/*
 * A082638  A077388 sorted and duplicates removed.
 * https://oeis.org/A082638
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th smallest distinct value of A077388(k), k>=1;
 *            computed by evaluating A077388(k) (search with sieve and sliding
 *            window) for increasing k until the sum of the first k+1 primes
 *            exceeds the current n-th smallest distinct value
 * Range:     u8 n <= 4, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A077388_a(idx_t n) {
    if (n == 0) return (seq_t)0;
    uint64_t limit = 2000;
    if ((uint64_t)n * 30 > limit) limit = (uint64_t)n * 30;
    for (;;) {
        char *comp = (char *)calloc((size_t)limit + 1, 1);
        if (!comp) exit(EXIT_FAILURE);
        size_t cnt = 0;
        uint64_t *pr = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)limit / 2 + 2));
        if (!pr) exit(EXIT_FAILURE);
        for (uint64_t i = 2; i <= limit; i++) {
            if (!comp[i]) {
                pr[cnt++] = i;
                for (uint64_t j = i * i; j <= limit && i * i <= limit; j += i) comp[j] = 1;
            }
        }
        free(comp);
        if (cnt >= (size_t)n) {
            seq_t sum = 0;
            size_t w = (size_t)n;
            for (size_t i = 0; i < w; i++) sum += (seq_t)pr[i];
            seq_t nn = (seq_t)n;
            size_t k = 0;
            for (;;) {
                if (sum % nn == 0) {
                    free(pr);
                    return sum;
                }
                if (k + w >= cnt) break;
                sum = sum + (seq_t)pr[k + w] - (seq_t)pr[k];
                k++;
            }
        }
        free(pr);
        limit *= 2;
    }
}

static bool A082638_isp(uint64_t x) {
    if (x < 2) return false;
    for (uint64_t d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    seq_t *u = mem_new(seq_t, N + 2);
    size_t cnt = 0;
    seq_t S = 0;          /* sum of first k primes */
    uint64_t p = 1;       /* last prime used */
    seq_t result = 0;
    for (idx_t k = 1;; k++) {
        seq_t v = A077388_a(k);
        /* insert into sorted distinct array of the N smallest */
        size_t pos = 0;
        while (pos < cnt && u[pos] < v) pos++;
        if (!(pos < cnt && u[pos] == v)) {
            if (pos < N) {
                size_t end = (cnt < N) ? cnt : N - 1;
                for (size_t i = end; i > pos; i--) u[i] = u[i - 1];
                u[pos] = v;
                if (cnt < N) cnt++;
            }
        }
        /* S = sum of first k+1 primes */
        if (k == 1) {
            p = 2; S = 2;
        }
        do { p++; } while (!A082638_isp(p));
        S += (seq_t)p;
        if (cnt == N && S > u[N - 1]) {
            result = u[N - 1];
            break;
        }
    }
    mem_free(u);
    return result;
}
