/*
 * A230414  Inverse function for injection A219650.
 * https://oeis.org/A230414
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A230423(n)/2, where A230423(n) is found by greedy
 *            decomposition of n into weights k!-1
 * Range:     u8 n <= 126, u16 n <= 5374, u32 n <= 10079, u64 n <= 10079,
 *            u128 n <= 10079, big any n
 * Validated: full, pass, 10080 terms through n = 10079 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

enum { A230414_FACT_MAX = 12 };
static seq_t A230414_fact[A230414_FACT_MAX + 1];
static bool A230414_fact_inited = false;

static void A230414_init_fact(void)
{
    if (A230414_fact_inited) return;
    A230414_fact[0] = (seq_t)1;
    for (int i = 1; i <= A230414_FACT_MAX; ++i)
        A230414_fact[i] = A230414_fact[i - 1] * (seq_t)i;
    A230414_fact_inited = true;
}

static seq_t A230423_a(idx_t n)
{
    A230414_init_fact();

    seq_t sn = (seq_t)n;

    int max_k = 0;
    for (int k = A230414_FACT_MAX; k >= 2; --k) {
        seq_t weight = A230414_fact[k] - (seq_t)1;
        if (weight <= sn) {
            max_k = k;
            break;
        }
    }
    if (max_k < 2) return (seq_t)0;

    seq_t rem    = sn;
    seq_t result = (seq_t)0;

    for (int k = max_k; k >= 2; --k) {
        seq_t weight = A230414_fact[k] - (seq_t)1;
        if (weight == (seq_t)0 || weight > rem) continue;

        seq_t d    = rem / weight;
        seq_t kseq = (seq_t)k;
        if (d > kseq) d = kseq;

        rem    -= d * weight;
        result += d * A230414_fact[k];
    }

    return (rem == (seq_t)0) ? result : (seq_t)0;
}

seq_t a(idx_t n)
{
    return A230423_a(n) / 2;
}
