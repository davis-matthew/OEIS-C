/*
 * A370130  a(n) = A369669(A276086(n)), where A369669 is the greatest common
 *          divisor of the first and second arithmetic derivative of n, and
 *          A276086 is the primorial base exp-function.
 * https://oeis.org/A370130
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   N = A276086(n) = Prod p^e, N' = Prod p^(e-1) * S with S = Sum e*rad(N)/p; if N' = Prod q^f
 *            then v_q(N'') = f - 1 unless q | f, so a(n) = gcd(N', N'') = Prod q^(f - [q does not divide f]);
 *            a(0) = 0 (exact products)
 * Range:     u8 n <= 57, u16 n <= 207, u32 n <= 1456, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   factor_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/factor_u128.h"

static const unsigned A370130_pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t r = (uint64_t)n;
    unsigned pr[20], ex[20];
    int c = 0;
    for (int k = 0; r; k++) {
        unsigned d = (unsigned)(r % A370130_pr[k]);
        r /= A370130_pr[k];
        if (d) { pr[c] = A370130_pr[k]; ex[c] = d; c++; }
    }
    unsigned __int128 rad = 1, S = 0;
    for (int i = 0; i < c; i++) rad *= pr[i];
    for (int i = 0; i < c; i++) S += (unsigned __int128)ex[i] * (rad / pr[i]);
    fu128 q[160];
    int f[160];
    int m = 0;
    for (int i = 0; i < c; i++) if (ex[i] > 1) { q[m] = pr[i]; f[m] = (int)ex[i] - 1; m++; }
    fu128 sp[128];
    int se[128];
    int sc = factor_u128(S, sp, se);
    for (int i = 0; i < sc; i++) {
        int j = 0;
        while (j < m && q[j] != sp[i]) j++;
        if (j == m) { q[m] = sp[i]; f[m] = 0; m++; }
        f[j] += se[i];
    }
    seq_t res = 1;
    for (int j = 0; j < m; j++) {
        int e = f[j] - ((fu128)f[j] % q[j] != 0 ? 1 : 0);
        for (int t = 0; t < e; t++) res *= (seq_t)q[j];
    }
    return res;
}
