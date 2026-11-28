/*
 * A269157  Indices of zeros in A268819.
 * https://oeis.org/A269157
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A268819(m) = 0, where A268819(m) =
 *            F(m,65537), F(p,q)=0 for p<=1; F(2p,q)=F(p,q) XOR (q XOR
 *            (q>>1)); F(2p+1,q)=F(q mod (2p+1),2p+1) XOR ((2p+1) AND q).
 *            Computed by a linear search with memoization
 * Range:     u8 n <= 10, u16 n <= 120, u32 n <= 121, u64 n <= 121,
 *            u128 n <= 121, big any n
 * Validated: full, pass, 121 terms through n = 121 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A268819_F(uint64_t p)
{
    uint64_t q = 65537ULL;
    uint64_t acc = 0;
    while (p > 1) {
        if (p & 1ULL) {
            acc ^= (p & q);
            uint64_t r = q % p;
            q = p;
            p = r;
        } else {
            acc ^= (q ^ (q >> 1));
            p >>= 1;
        }
    }
    return acc;
}

#define A269157_CACHE 8192
static uint64_t A269157_terms[A269157_CACHE];
static uint64_t A269157_count = 0;
static uint64_t A269157_next = 1;

seq_t a(idx_t n)
{
    uint64_t want = (uint64_t)n;
    while (A269157_count < want && A269157_count < A269157_CACHE) {
        uint64_t m = A269157_next++;
        if (A268819_F(m) == 0) {
            A269157_terms[A269157_count++] = m;
        }
    }
    if (want <= A269157_count) {
        return (seq_t)A269157_terms[want - 1];
    }
    /* beyond cache: continue scanning without storing */
    uint64_t cnt = A269157_count;
    uint64_t m = A269157_next;
    uint64_t last = A269157_terms[A269157_CACHE - 1];
    while (cnt < want) {
        if (A268819_F(m) == 0) {
            cnt++;
            last = m;
        }
        m++;
    }
    return (seq_t)last;
}
