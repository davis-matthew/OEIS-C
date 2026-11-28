/*
 * A332544  a(n) = (k+1)*n + k*(k+1)/2, where k = A332542(n).
 * https://oeis.org/A332544
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (k+1)*n + k*(k+1)/2, k = A332542(n) = smallest k>=1 with
 *            (n+k+1) | n(n-1) and 2(n+k+1) | (k+1)(2n+k); found by divisor
 *            search
 * Range:     u8 n <= 7, u16 n <= 31, u32 n <= 2143, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9998 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A332544_MAXD 16384

static void A332544_gen(const uint64_t *pr, const uint32_t *ex, int pcnt, int idx,
                        uint64_t cur, uint64_t *divs, size_t *cnt)
{
    if (idx == pcnt) {
        if (*cnt < A332544_MAXD) divs[(*cnt)++] = cur;
        return;
    }
    uint64_t mult = 1;
    for (uint32_t e = 0; e <= ex[idx]; ++e) {
        A332544_gen(pr, ex, pcnt, idx + 1, cur * mult, divs, cnt);
        mult *= pr[idx];
    }
}

seq_t a(idx_t n)
{
    uint64_t nn = (uint64_t)n;
    if (nn < 3) return 0;
    uint64_t tmp = nn * (nn - 1);
    uint64_t pr[64];
    uint32_t ex[64];
    int pc = 0;
    for (uint64_t p = 2; p * p <= tmp; ++p) {
        if (tmp % p == 0) {
            uint32_t e = 0;
            while (tmp % p == 0) { tmp /= p; ++e; }
            pr[pc] = p; ex[pc] = e; ++pc;
        }
    }
    if (tmp > 1) { pr[pc] = tmp; ex[pc] = 1; ++pc; }

    static uint64_t divs[A332544_MAXD];
    size_t cnt = 0;
    A332544_gen(pr, ex, pc, 0, 1, divs, &cnt);

    uint64_t best = 0;
    int found = 0;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t m = divs[i];
        if (m <= nn + 1) continue;
        if (found && m >= best) continue;
        unsigned __int128 prod = (unsigned __int128)(m - nn) * (unsigned __int128)(nn + m - 1);
        unsigned __int128 S = prod / 2;
        if (S % m == 0) { best = m; found = 1; }
    }
    if (!found) return 0;
    uint64_t k64 = best - nn - 1;
    seq_t k = (seq_t)k64;
    return (k + 1) * (seq_t)n + k * (k + 1) / 2;
}
