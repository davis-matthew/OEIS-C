/*
 * A057508  Self-inverse permutation of natural numbers induced by the
 *          function 'reverse' (present in programming languages like Lisp,
 *          Scheme, Prolog and Haskell) when it acts on symbolless
 *          S-expressions encoded by A014486/A063171.
 * https://oeis.org/A057508
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = rank of the Dyck word obtained from the n-th Dyck word
 *            (A014486) by reversing the order of its top-level primitive
 *            components (shallow Lisp 'reverse'); computed by unranking,
 *            reversing and re-ranking
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef unsigned __int128 a057508_u128;

#define A057508_R 161
static a057508_u128 a057508_f[A057508_R][A057508_R + 1];
static bool a057508_init = false;

static void a057508_build(void)
{
    int r, b;
    for (r = 0; r < A057508_R; ++r)
        for (b = 0; b <= A057508_R; ++b)
            a057508_f[r][b] = 0;
    a057508_f[0][0] = 1;
    for (r = 1; r < A057508_R; ++r) {
        for (b = 0; b < A057508_R; ++b) {
            a057508_u128 v = a057508_f[r - 1][b + 1];
            if (b > 0) v += a057508_f[r - 1][b - 1];
            a057508_f[r][b] = v;
        }
    }
    a057508_init = true;
}

seq_t a(idx_t n)
{
    if (!a057508_init) a057508_build();
    if (n == 0) return (seq_t)0;

    a057508_u128 m = (a057508_u128)(n - 1);
    a057508_u128 cum = 0;
    int k = 1;
    while (1) {
        a057508_u128 cat = a057508_f[2 * k][0];
        if (m < cat) break;
        m -= cat;
        cum += cat;
        ++k;
    }
    int len = 2 * k;
    unsigned char bits[A057508_R + 2];
    unsigned char out[A057508_R + 2];
    int pos, bal = 0;
    a057508_u128 idx = m;

    for (pos = 0; pos < len; ++pos) {
        int rem = len - pos;
        a057508_u128 cnt0 = 0;
        if (bal > 0) cnt0 = a057508_f[rem - 1][bal - 1];
        if (idx < cnt0) {
            bits[pos] = 0;
            --bal;
        } else {
            idx -= cnt0;
            bits[pos] = 1;
            ++bal;
        }
    }

    /* reverse order of top-level components */
    int end = len; /* exclusive end of the remaining prefix */
    int op = 0;
    while (end > 0) {
        /* find start of last component: scan back until balance returns to 0 */
        int s = end - 1;
        int d = 0;
        for (; s >= 0; --s) {
            d += bits[s] ? -1 : 1; /* going backwards: a 0 is an opener */
            if (d == 0) break;
        }
        for (int i = s; i < end; ++i) out[op++] = bits[i];
        end = s;
    }

    a057508_u128 r2 = 0;
    bal = 0;
    for (pos = 0; pos < len; ++pos) {
        int rem = len - pos;
        if (out[pos]) {
            if (bal > 0) r2 += a057508_f[rem - 1][bal - 1];
            ++bal;
        } else {
            --bal;
        }
    }
    return (seq_t)(cum + r2 + 1);
}
