/*
 * A291278  Primes p such that p does not divide any term of the Apery-like
 *          sequence A006077.
 * https://oeis.org/A291278
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over primes p: p is a term iff p divides none of
 *            A006077(r), r = 0..p-1 (Lucas congruences make these enough).
 *            Each check runs the recurrence (n+1)^2*a(n+1) = (9n^2+9n+3)*a(n)
 *            - 27*n^2*a(n-1), a(0) = 1, a(1) = 3, mod p, without the
 *            denominators: x(m) = (m!)^2 * a(m), so x(m+1) = (9m^2+9m+3...
 * Range:     u8 n <= 20, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/is_prime.h"

/* true if p divides no term A006077(r), r = 0..p-1 */
static bool A291278_good(uint64_t p) {
    uint64_t prev, cur, m;
    if (p == 2) return true;            /* a(0)=1, a(1)=3 are odd */
    prev = 1 % p;
    cur = 3 % p;
    if (cur == 0) return false;
    for (m = 1; m + 1 <= p - 1; m++) {
        uint64_t mm = m % p;
        uint64_t msq = mm * mm % p;
        uint64_t m4 = msq * msq % p;
        uint64_t c = (9 * msq + 9 * mm + 3) % p;
        uint64_t t1 = c * cur % p;
        uint64_t t2 = (27 % p) * m4 % p * prev % p;
        uint64_t nx = (t1 + p - t2) % p;
        prev = cur;
        cur = nx;
        if (cur == 0) return false;
    }
    return true;
}

static uint64_t *A291278_list = NULL;
static idx_t A291278_cap = 0;
static idx_t A291278_cnt = 0;
static uint64_t A291278_next = 2;

seq_t a(idx_t n) {
    while (A291278_cnt < n) {
        uint64_t p = A291278_next++;
        if (!is_prime((idx_t)p)) continue;
        if (A291278_good(p)) {
            if (A291278_cnt >= A291278_cap) {
                idx_t nc = A291278_cap ? A291278_cap * 2 : 1024;
                uint64_t *np = (uint64_t *)realloc(A291278_list, (size_t)nc * sizeof(uint64_t));
                if (np == NULL) return 0;
                A291278_list = np;
                A291278_cap = nc;
            }
            A291278_list[A291278_cnt++] = p;
        }
    }
    return (seq_t)A291278_list[n - 1];
}
