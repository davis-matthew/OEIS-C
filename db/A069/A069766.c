/*
 * A069766  Self-inverse permutation of natural numbers induced by the
 *          automorphism RotateHandshakes180 (A069771) or xReflectHandshakes
 *          (A069772) acting on the symmetric parenthesizations encoded by
 *          A061855.
 * https://oeis.org/A069766
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index in A061855 of the symmetric Dyck word obtained from
 *            A061855(n) by rotating its chord diagram (matching) by 180
 *            degrees (shift of all positions by half the word length);
 *            self-inverse
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool rh_init = false;
static uint64_t rh_dp[66][66];
static uint64_t rh_cum[66];

static uint64_t rh_sat_add(uint64_t a, uint64_t b)
{
    uint64_t s = a + b;
    return (s < a) ? UINT64_MAX : s;
}

static void rh_init_tables(void)
{
    if (rh_init) return;
    rh_init = true;
    for (int bal = 0; bal <= 65; ++bal) rh_dp[0][bal] = 1;
    for (int rem = 1; rem <= 65; ++rem) {
        for (int bal = 0; bal <= 65; ++bal) {
            uint64_t v = 0;
            if (bal + 1 <= 65) v = rh_sat_add(v, rh_dp[rem - 1][bal + 1]);
            if (bal > 0) v = rh_sat_add(v, rh_dp[rem - 1][bal - 1]);
            rh_dp[rem][bal] = v;
        }
    }
    rh_cum[0] = 0;
    for (int k = 1; k <= 65; ++k)
        rh_cum[k] = rh_sat_add(rh_cum[k - 1], rh_dp[k - 1][1]);
}

seq_t a(idx_t n)
{
    rh_init_tables();
    if (n == 0) return (seq_t)0;

    uint64_t N = (uint64_t)n;
    int k = 1;
    while (k < 65 && rh_cum[k] < N) ++k;
    uint64_t offset = N - rh_cum[k - 1] - 1;

    int w[140];
    int partner[140];
    int stack[140];

    /* unrank first half */
    w[0] = 1;
    int bal = 1;
    for (int pos = 1; pos < k; ++pos) {
        int rem = k - pos - 1;
        uint64_t c0 = 0;
        if (bal > 0) c0 = rh_dp[rem][bal - 1];
        if (offset < c0) {
            w[pos] = 0;
            bal--;
        } else {
            offset -= c0;
            w[pos] = 1;
            bal++;
        }
    }
    int L = 2 * k;
    for (int i = 0; i < k; ++i) w[k + i] = 1 - w[k - 1 - i];

    /* matching */
    int sp = 0;
    for (int i = 0; i < L; ++i) {
        if (w[i]) stack[sp++] = i;
        else {
            int j = stack[--sp];
            partner[i] = j;
            partner[j] = i;
        }
    }

    /* rotate by k and rebuild first half */
    int t[80];
    for (int q = 0; q < k; ++q) {
        /* new position q corresponds to old position (q + k) % L = q + k */
        int op = q + k;
        int pp = partner[op];
        int np = (pp + k) % L;
        t[q] = (np > q) ? 1 : 0;
    }

    /* rank */
    uint64_t off = 0;
    bal = 1;
    for (int pos = 1; pos < k; ++pos) {
        int rem = k - pos - 1;
        if (t[pos]) {
            if (bal > 0) off += rh_dp[rem][bal - 1];
            bal++;
        } else {
            bal--;
        }
    }
    return (seq_t)(rh_cum[k - 1] + off + 1);
}
