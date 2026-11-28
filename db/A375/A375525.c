/*
 * A375525  a(n) = numerator of Sum_{i=1..n} 1/A031216(i).
 * https://oeis.org/A375525
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = numerator of Sum_{i=1..n} 1/A031216(i), where A031216(i)
 *            is prime(i) written in decimal and read in base 11; computed
 *            with a running reduced fraction
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 15, u64 n <= 24, u128 n <= 46,
 *            big any n
 * Validated: full, pass, 882 terms through n = 882 (2026-11-26)
 * Helpers:   gcd, mem, sieve_first_n_primes
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/sieve_first_n_primes.h"
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t *A375525_nums = NULL;
static size_t A375525_cnt = 0;
static seq_t A375525_cn = 0, A375525_cd = 1;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A375525_cnt < (size_t)n) {
        uint32_t *primes = NULL;
        size_t pc = 0;
        sieve_first_n_primes(n, &primes, &pc);
        seq_t *nn = mem_new(seq_t, (size_t)n);
        for (size_t i = 0; i < A375525_cnt; i++) nn[i] = A375525_nums[i];
        if (A375525_nums) mem_free(A375525_nums);
        A375525_nums = nn;
        for (size_t i = A375525_cnt; i < (size_t)n; i++) {
            uint32_t p = primes[i];
            int digits[20];
            int dc = 0;
            while (p > 0) { digits[dc++] = (int)(p % 10); p /= 10; }
            seq_t b = 0;
            for (int k = dc; k > 0; --k) b = b * 11 + (seq_t)digits[k - 1];
            if (i == 0) {
                A375525_cn = 1;
                A375525_cd = b;
            } else {
                seq_t g = gcd(A375525_cd, b);
                seq_t dg = A375525_cd / g;
                seq_t newn = A375525_cn * (b / g) + dg;
                seq_t newd = dg * b;
                seq_t g2 = gcd(newn, newd);
                A375525_cn = newn / g2;
                A375525_cd = newd / g2;
            }
            A375525_nums[i] = A375525_cn;
        }
        free(primes);
        A375525_cnt = (size_t)n;
    }
    return A375525_nums[n - 1];
}
