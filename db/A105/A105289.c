/*
 * A105289  Indices of Lucas 5-step numbers A074048 which have a nontrivial
 *          divisor in common with index.
 * https://oeis.org/A105289
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th k >= 1 with gcd(k, A074048(k)) > 1, where A074048(j)
 *            =
 *            A074048(j-1)+A074048(j-2)+A074048(j-3)+A074048(j-4)+A074048(j-5),
 *            A074048(0..4) = 5,1,3,7,15; search over k, computing A074048(k)
 *            mod k by 5x5 matrix power
 * Range:     u8 n <= 48, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static void A105289_mm(const uint64_t A[5][5], const uint64_t B[5][5], uint64_t C[5][5], uint64_t m)
{
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            uint64_t s = 0;
            for (int t = 0; t < 5; t++) {
                s = (s + (A[i][t] * B[t][j]) % m) % m;
            }
            C[i][j] = s;
        }
    }
}

static uint64_t A105289_lucas5_mod(uint64_t k, uint64_t m)
{
    uint64_t R[5][5], B[5][5], T[5][5];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            R[i][j] = (i == j) ? 1 % m : 0;
            B[i][j] = 0;
        }
    }
    for (int i = 0; i < 4; i++) B[i][i + 1] = 1 % m;
    for (int j = 0; j < 5; j++) B[4][j] = 1 % m;
    uint64_t e = k;
    while (e) {
        if (e & 1) {
            A105289_mm(R, B, T, m);
            for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) R[i][j] = T[i][j];
        }
        e >>= 1;
        if (e) {
            A105289_mm(B, B, T, m);
            for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) B[i][j] = T[i][j];
        }
    }
    static const uint64_t v0[5] = {5, 1, 3, 7, 15};
    uint64_t s = 0;
    for (int j = 0; j < 5; j++) {
        s = (s + (R[0][j] * (v0[j] % m)) % m) % m;
    }
    return s;
}

static uint64_t A105289_g(uint64_t a, uint64_t b)
{
    while (b) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static uint64_t *A105289_terms = 0;
static uint64_t A105289_cnt = 0, A105289_cap = 0, A105289_next = 2;

seq_t a(idx_t n)
{
    while (A105289_cnt < (uint64_t)n) {
        uint64_t k = A105289_next++;
        uint64_t r = A105289_lucas5_mod(k, k);
        if (A105289_g(k, r) > 1) {
            if (A105289_cnt == A105289_cap) {
                A105289_cap = A105289_cap ? A105289_cap * 2 : 1024;
                A105289_terms = (uint64_t *)realloc(A105289_terms, A105289_cap * sizeof(uint64_t));
            }
            A105289_terms[A105289_cnt++] = k;
        }
    }
    return (seq_t)A105289_terms[n - 1];
}
