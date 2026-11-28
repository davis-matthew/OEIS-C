/*
 * A005932  Erroneous version of A003781.
 * https://oeis.org/A005932
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(4k) = r_7(k) = [q^k] phi(q)^7 (the erroneous terms); a(4k+3) =
 *            [q^(4k+3)] phi(q)^3*(phi(q)^4 + 7*phi(-q)^4)/8 (as in A003781);
 *            a(n) = 0 for n == 1, 2 (mod 4). Here phi(q) = 1 + 2*Sum_{j>=1}
 *            q^(j^2) and r_4(m) = 8*Sum_{d|m, 4∤d} d
 * Range:     i8 n <= 2, i16 n <= 18, i32 n <= 22, i64 n <= 22, i128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

/* SHARED_HELPER: coefficients of phi(q)^e (sums of e squares r_e(m)) for m <= N */
static seq_t *A005932_theta_power(size_t N, int e) {
    seq_t *cur = mem_new(seq_t, N + 1);
    cur[0] = 1;
    for (int t = 0; t < e; t++) {
        seq_t *nxt = mem_new(seq_t, N + 1);
        for (size_t i = 0; i <= N; i++) {
            seq_t s = cur[i];
            for (size_t j = 1; j * j <= i; j++) s += 2 * cur[i - j * j];
            nxt[i] = s;
        }
        mem_free(cur);
        cur = nxt;
    }
    return cur;
}

static seq_t A005932_e7star(size_t N) {
    seq_t *r3 = A005932_theta_power(N, 3);
    seq_t *r4 = mem_new(seq_t, N + 1);
    r4[0] = 1;
    for (size_t d = 1; d <= N; d++) {
        if (d % 4 == 0) continue;
        for (size_t m = d; m <= N; m += d) r4[m] += (seq_t)8 * (seq_t)d;
    }
    seq_t total = 0;
    for (size_t k = 0; k <= N; k++) {
        size_t m = N - k;
        if (m % 2 == 0) total += r3[k] * r4[m] * 8;
        else total -= r3[k] * r4[m] * 6;
    }
    mem_free(r3);
    mem_free(r4);
    return total / 8;
}

seq_t a(idx_t n) {
    idx_t r = n % 4;
    if (r == 1 || r == 2) return 0;
    if (r == 0) {
        size_t k = (size_t)(n / 4);
        seq_t *r7 = A005932_theta_power(k, 7);
        seq_t res = r7[k];
        mem_free(r7);
        return res;
    }
    return A005932_e7star((size_t)n);
}
