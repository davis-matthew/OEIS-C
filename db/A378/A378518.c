/*
 * A378518  a(n) = n - A019565(A048675(n)), where A019565 and A048675 are
 *          base-2 exp and log-functions.
 * https://oeis.org/A378518
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n - A097248(n), where A097248(n) = A019565(A048675(n)) is
 *            the squarefree fixed point reached by repeatedly replacing each
 *            p^2 dividing k with nextprime(p). This stays <= n, so nothing
 *            overflows (2^PrimePi(p) does not appear)
 * Range:     u8 n <= 287, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A378518_isp(uint64_t n)
{
    if (n < 2) return false;
    if (n < 4) return true;
    if ((n & 1) == 0 || n % 3 == 0) return false;
    for (uint64_t d = 5; d * d <= n; d += 6)
        if (n % d == 0 || n % (d + 2) == 0) return false;
    return true;
}

static uint64_t A378518_nextp(uint64_t p)
{
    uint64_t c = p + 1;
    while (!A378518_isp(c)) ++c;
    return c;
}

/* one step of A097246; sets *changed if any square factor was replaced */
static uint64_t A378518_step(uint64_t m, bool *changed)
{
    uint64_t res = 1;
    *changed = false;
    for (uint64_t d = 2; d * d <= m; d += (d == 2 ? 1 : 2)) {
        if (m % d != 0) continue;
        int e = 0;
        while (m % d == 0) { m /= d; ++e; }
        if (e & 1) res *= d;
        if (e >= 2) {
            uint64_t np = A378518_nextp(d);
            for (int i = 0; i < (e >> 1); ++i) res *= np;
            *changed = true;
        }
    }
    if (m > 1) res *= m;
    return res;
}

static uint64_t A378518_A097248(uint64_t k)
{
    if (k <= 1) return 1;
    for (;;) {
        bool ch;
        uint64_t nk = A378518_step(k, &ch);
        if (!ch) break;
        k = nk;
    }
    return k;
}

seq_t a(idx_t n)
{
    uint64_t f = A378518_A097248((uint64_t)n);
    return (seq_t)((uint64_t)n - f);
}
