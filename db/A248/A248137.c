/*
 * A248137  Least positive integer m such that m + n divides M(m) + M(n),
 *          where M(.) is given by A001006.
 * https://oeis.org/A248137
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = least m >= 1 with (m+n) | M(m)+M(n), where M =
 *            A001006 is computed exactly as a multiprecision integer by the
 *            recurrence (k+2)*M(k) = (2k+1)*M(k-1) + 3(k-1)*M(k-2), M(0) =
 *            M(1) = 1, and reduced mod m+n
 * Range:     u8 n <= 8, u16 n <= 10, u32 n <= 2187, u64 n <= 2187,
 *            u128 n <= 2187, big any n
 * Validated: full, pass, 2187 terms through n = 2187 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

typedef struct { uint32_t *d; size_t len, cap; } A248137_big;

static void A248137_reserve(A248137_big *b, size_t c) {
    if (b->cap < c) {
        size_t nc = b->cap ? b->cap : 16;
        while (nc < c) nc *= 2;
        b->d = (uint32_t *)realloc(b->d, nc * sizeof(uint32_t));
        b->cap = nc;
    }
}

static void A248137_set1(A248137_big *b) {
    A248137_reserve(b, 1);
    b->d[0] = 1; b->len = 1;
}

/* res = ((2k+1)*A + 3(k-1)*B) / (k+2), A = M(k-1), B = M(k-2) */
static void A248137_step(A248137_big *res, const A248137_big *A, const A248137_big *B, uint64_t k) {
    uint64_t c1 = 2 * k + 1, c2 = 3 * (k - 1), dv = k + 2;
    size_t L = A->len > B->len ? A->len : B->len;
    A248137_reserve(res, L + 3);
    uint64_t carry = 0;
    size_t i;
    for (i = 0; i < L; i++) {
        uint64_t t = carry;
        uint64_t lo = 0;
        if (i < A->len) {
            uint64_t p = (uint64_t)A->d[i] * c1;
            t += p & 0xFFFFFFFFu; lo = p >> 32;
        }
        if (i < B->len) {
            uint64_t p = (uint64_t)B->d[i] * c2;
            t += p & 0xFFFFFFFFu; lo += p >> 32;
        }
        res->d[i] = (uint32_t)t;
        carry = (t >> 32) + lo;
    }
    while (carry) { res->d[i++] = (uint32_t)carry; carry >>= 32; }
    res->len = i;
    uint64_t r = 0;
    for (size_t j = res->len; j-- > 0;) {
        uint64_t cur = (r << 32) | res->d[j];
        res->d[j] = (uint32_t)(cur / dv);
        r = cur % dv;
    }
    while (res->len > 1 && res->d[res->len - 1] == 0) res->len--;
}

static uint64_t A248137_mod(const A248137_big *b, uint64_t m) {
    uint64_t r = 0;
    for (size_t j = b->len; j-- > 0;) r = ((r << 32) | b->d[j]) % m;
    return r;
}

seq_t a(idx_t n) {
    A248137_big x = {NULL, 0, 0}, y = {NULL, 0, 0}, z = {NULL, 0, 0}, Mn = {NULL, 0, 0};
    A248137_big *p2 = &x, *p1 = &y, *cur = &z, *tmp;

    /* compute M(n) exactly */
    A248137_set1(p2); A248137_set1(p1);
    if (n <= 1) {
        A248137_set1(&Mn);
    } else {
        for (uint64_t k = 2; k <= n; k++) {
            A248137_step(cur, p1, p2, k);
            tmp = p2; p2 = p1; p1 = cur; cur = tmp;
        }
        A248137_reserve(&Mn, p1->len);
        memcpy(Mn.d, p1->d, p1->len * sizeof(uint32_t));
        Mn.len = p1->len;
    }

    /* search m */
    A248137_set1(p2); A248137_set1(p1);   /* p2 = M(0), p1 = M(1) */
    uint64_t m = 1, result;
    for (;;) {
        uint64_t d = m + (uint64_t)n;
        uint64_t s = (A248137_mod(p1, d) + A248137_mod(&Mn, d)) % d;
        if (s == 0) { result = m; break; }
        m++;
        A248137_step(cur, p1, p2, m);
        tmp = p2; p2 = p1; p1 = cur; cur = tmp;
    }

    free(x.d); free(y.d); free(z.d); free(Mn.d);
    return (seq_t)result;
}
