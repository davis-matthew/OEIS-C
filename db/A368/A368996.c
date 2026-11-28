/*
 * A368996  Numbers k for which there is a prime p such that p^p divides
 *          A342001(k).
 * https://oeis.org/A368996
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that p^p divides A342001(k) for some
 *            prime p (A342001(1)=0); found by search
 * Range:     u8 n <= 53, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

typedef unsigned __int128 u128_t368996;

static u128_t368996 A342001_val(uint64_t n)
{
    if (n <= 1) return 0;
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    uint64_t t = n;
    for (uint64_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            pr[cnt] = p; ex[cnt] = e; ++cnt;
        }
    }
    if (t > 1) { pr[cnt] = t; ex[cnt] = 1; ++cnt; }
    u128_t368996 rad = 1;
    for (size_t i = 0; i < cnt; ++i) rad *= pr[i];
    u128_t368996 r = 0;
    for (size_t i = 0; i < cnt; ++i) r += (u128_t368996)ex[i] * (rad / pr[i]);
    return r;
}

static int A368996_ok(uint64_t k)
{
    u128_t368996 v = A342001_val(k);
    if (v == 0) return 1;
    static const unsigned ps[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    for (size_t i = 0; i < sizeof(ps) / sizeof(ps[0]); ++i) {
        unsigned p = ps[i];
        u128_t368996 pw = 1;
        int over = 0;
        for (unsigned j = 0; j < p; ++j) {
            if (pw > v / p) { over = 1; break; }
            pw *= p;
        }
        if (over) break;
        if (v % pw == 0) return 1;
    }
    return 0;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 0;
    while (count < (uint64_t)n) {
        ++k;
        if (A368996_ok(k)) ++count;
    }
    return (seq_t)k;
}
