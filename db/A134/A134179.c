/*
 * A134179  Primes in A007468.
 * https://oeis.org/A134179
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th prime among the terms of A007468, where A007468(m) =
 *            Sum_{i=1..m} prime(i + m(m-1)/2); found by iterating m and
 *            testing primality
 * Range:     u8 n <= 3, u16 n <= 8, u32 n <= 46, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: full, pass, 52 terms through n = 52 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static uint64_t *A134179_pr = NULL;
static uint64_t A134179_cnt = 0;
static uint64_t A134179_lim = 0;

static void A134179_ensure(uint64_t k) {
    while (A134179_cnt < k) {
        uint64_t lim = A134179_lim == 0 ? 1000 : A134179_lim * 2;
        char *s = (char *)calloc(lim + 1, 1);
        uint64_t c = 0;
        for (uint64_t i = 2; i <= lim; i++) {
            if (!s[i]) {
                c++;
                for (uint64_t j = i * i; j <= lim && i <= lim / i; j += i) s[j] = 1;
            }
        }
        free(A134179_pr);
        A134179_pr = (uint64_t *)malloc((c + 1) * sizeof(uint64_t));
        c = 0;
        for (uint64_t i = 2; i <= lim; i++) if (!s[i]) A134179_pr[c++] = i;
        A134179_cnt = c;
        A134179_lim = lim;
        free(s);
    }
}

static bool A134179_isp(seq_t v) {
    if (v < 2) return false;
    if (v % 2 == 0) return v == 2;
    if (v % 3 == 0) return v == 3;
    for (seq_t i = 5; i <= v / i; i += 6) {
        if (v % i == 0 || v % (i + 2) == 0) return false;
    }
    return true;
}

static seq_t A134179_terms[4096];
static idx_t A134179_found = 0;
static idx_t A134179_m = 0;

seq_t a(idx_t n) {
    while (A134179_found < n) {
        A134179_m++;
        idx_t m = A134179_m;
        idx_t start = 1 + m * (m - 1) / 2;
        idx_t end = start + m - 1;
        A134179_ensure(end);
        seq_t sum = 0;
        for (idx_t i = start; i <= end; i++) sum += (seq_t)A134179_pr[i - 1];
        if (A134179_isp(sum)) {
            A134179_terms[A134179_found++] = sum;
        }
    }
    return A134179_terms[n - 1];
}
