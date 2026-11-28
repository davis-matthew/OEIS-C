/*
 * A365386  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A331410(i) = A331410(j) and A365385(i) = A365385(j) for all i,
 *          j >= 1.
 * https://oeis.org/A365386
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of the ordered pair
 *            [A331410(n), A365385(n)]: each new pair gets the next unused
 *            label, found by scanning n = 1, 2, 3, ... in order
 * Range:     u8 n <= 33340, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   largest_prime_factor
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/largest_prime_factor.h"

static bool A365386_ispow2(uint64_t x)
{
    return x != 0 && (x & (x - 1)) == 0;
}

/* A331410(n) */
static uint64_t A365386_f1(uint64_t n)
{
    uint64_t curr = n, cnt = 0;
    if (n <= 1) return 0;
    while (!A365386_ispow2(curr)) {
        uint64_t p = largest_prime_factor(curr);
        curr += curr / p;
        ++cnt;
    }
    return cnt;
}

static const int A365386_pr[20] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71
};

/* A365385(n) = A331410(A163511(n)) */
static uint64_t A365386_f2(uint64_t n)
{
    int ex[20];
    int i;
    for (i = 0; i < 20; ++i) ex[i] = 0;
    if (n == 0) return 0;
    int cnt = 0;
    int prev = 0, bitpos = 1;
    uint64_t tmp = n;
    while (tmp) {
        if (tmp & 1) {
            if (cnt >= 20) return 0;
            ex[cnt] += bitpos - prev - 1;
            prev = bitpos;
            ++cnt;
        }
        ++bitpos;
        tmp >>= 1;
    }
    ex[cnt - 1] += 1;
    uint64_t steps = 0;
    for (;;) {
        int top = 19;
        while (top > 0 && ex[top] == 0) --top;
        if (top == 0) break;
        int p = A365386_pr[top];
        ex[top]--;
        int m = p + 1;
        for (i = 0; i < 20 && m > 1; ++i) {
            while (m % A365386_pr[i] == 0) {
                m /= A365386_pr[i];
                ex[i]++;
            }
        }
        ++steps;
    }
    return steps;
}

seq_t a(idx_t n)
{
    static uint64_t *pa = 0, *pb = 0;
    static uint32_t *res = 0;
    static size_t ndist = 0, done = 0, rcap = 0, dcap = 0;

    if (n < 1) return 0;
    if ((size_t)n > done) {
        if ((size_t)n > rcap) {
            size_t nc = rcap ? rcap : 1024;
            while (nc < (size_t)n) nc *= 2;
            res = (uint32_t *)realloc(res, nc * sizeof(uint32_t));
            rcap = nc;
        }
        size_t k;
        for (k = done + 1; k <= (size_t)n; ++k) {
            uint64_t x = A365386_f1((uint64_t)k);
            uint64_t y = A365386_f2((uint64_t)k);
            size_t j;
            for (j = 0; j < ndist; ++j)
                if (pa[j] == x && pb[j] == y) break;
            if (j == ndist) {
                if (ndist >= dcap) {
                    dcap = dcap ? dcap * 2 : 256;
                    pa = (uint64_t *)realloc(pa, dcap * sizeof(uint64_t));
                    pb = (uint64_t *)realloc(pb, dcap * sizeof(uint64_t));
                }
                pa[ndist] = x;
                pb[ndist] = y;
                ++ndist;
            }
            res[k - 1] = (uint32_t)(j + 1);
        }
        done = (size_t)n;
    }
    return (seq_t)res[(size_t)n - 1];
}
