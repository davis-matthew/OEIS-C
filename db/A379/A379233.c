/*
 * A379233  Numbers k such that A003961(k) = 2k +- 3, multiplied by the sign
 *          of difference A003961(k)-2k, where A003961 is fully multiplicative
 *          with a(prime(i)) = prime(i+1).
 * https://oeis.org/A379233
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, hard, more
 * Formula:   a(n) = sign(A252748(k))*k over the increasing k with
 *            |A003961(k)-2k| = 3; found by a segmented sieve search up to
 *            26e6
 * Range:     i8 n <= 3, i16 n <= 9, i32 n <= 14, i64 n <= 14, i128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static int a379233_cnt = -1;
static long long a379233_terms[64];
static unsigned a379233_np_cnt;
static unsigned a379233_pr[2000];

static bool a379233_isp(uint64_t x) {
    if (x < 2) return false;
    for (unsigned i = 0; i < a379233_np_cnt; i++) {
        uint64_t p = a379233_pr[i];
        if (p * p > x) return true;
        if (x % p == 0) return false;
    }
    return true;
}

static void a379233_run(void) {
    const uint64_t LIMIT = 26000000ULL;
    const uint32_t SEG = 1u << 20;
    char *comp = (char *)calloc(8200, 1);
    a379233_np_cnt = 0;
    for (unsigned i = 2; i < 8200; i++) {
        if (!comp[i]) {
            if (a379233_np_cnt < 2000) a379233_pr[a379233_np_cnt++] = i;
            for (unsigned j = i * i; j < 8200; j += i) comp[j] = 1;
        }
    }
    free(comp);
    uint32_t *rem = (uint32_t *)malloc(SEG * sizeof(uint32_t));
    uint64_t *prod = (uint64_t *)malloc(SEG * sizeof(uint64_t));
    a379233_cnt = 0;
    for (uint64_t lo = 1; lo <= LIMIT && a379233_cnt < 60; lo += SEG) {
        uint64_t hi = lo + SEG;
        for (uint32_t i = 0; i < SEG; i++) { rem[i] = (uint32_t)(lo + i); prod[i] = 1; }
        for (unsigned pi = 0; pi < a379233_np_cnt; pi++) {
            uint64_t p = a379233_pr[pi];
            if (p * p >= hi) break;
            uint64_t q = a379233_pr[pi + 1];
            uint64_t first = ((lo + p - 1) / p) * p;
            for (uint64_t m = first; m < hi; m += p) {
                uint32_t idx = (uint32_t)(m - lo);
                uint32_t r = rem[idx];
                uint64_t pr = prod[idx];
                while (r % p == 0) { r /= (uint32_t)p; pr *= q; }
                rem[idx] = r;
                prod[idx] = pr;
            }
        }
        for (uint32_t i = 0; i < SEG; i++) {
            uint64_t k = lo + i;
            if (k > LIMIT) break;
            if (k < 2) continue;
            uint64_t pd = prod[i];
            uint64_t r = rem[i];
            for (int s = 0; s < 2; s++) {
                uint64_t t = s == 0 ? 2 * k - 3 : 2 * k + 3;
                bool ok = false;
                if (r == 1) {
                    ok = (pd == t);
                } else if (t % pd == 0) {
                    uint64_t np = t / pd;
                    if (np > r && a379233_isp(np)) {
                        ok = true;
                        for (uint64_t m = r + 1; m < np; m++)
                            if (a379233_isp(m)) { ok = false; break; }
                    }
                }
                if (ok) {
                    if (a379233_cnt < 64)
                        a379233_terms[a379233_cnt++] = s == 0 ? -(long long)k : (long long)k;
                    break;
                }
            }
        }
    }
    free(rem);
    free(prod);
}

seq_t a(idx_t n) {
    if (a379233_cnt < 0) a379233_run();
    if (n < 1 || n > (idx_t)a379233_cnt) return 0;
    return (seq_t)a379233_terms[n - 1];
}
