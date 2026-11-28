/*
 * A081748  a(n) = (A081746(n) - n)/4.
 * https://oeis.org/A081748
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A081746(n) - n)/4, periodic with period 648; computed by
 *            running A081746's recurrence (a(1)=1; a(k)=a(k-1)-3 if k already
 *            a term, else a(k-1)+5) for one period and reducing n mod 648
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A081748_PERIOD 648
#define A081748_SEEN 16384

static long long A081748_tab[A081748_PERIOD + 1];
static bool A081748_ready = false;

static void A081748_init(void)
{
    static bool seen[A081748_SEEN];
    long long prev = 1;
    int k;
    for (k = 0; k < A081748_SEEN; ++k) seen[k] = false;
    A081748_tab[1] = 0;
    seen[1] = true;
    for (k = 2; k <= A081748_PERIOD; ++k) {
        long long v = seen[k] ? prev - 3 : prev + 5;
        if (v >= 0 && v < A081748_SEEN) seen[v] = true;
        A081748_tab[k] = (v - k) / 4;
        prev = v;
    }
    A081748_ready = true;
}

seq_t a(idx_t n)
{
    if (!A081748_ready) A081748_init();
    if (n == 0) return (seq_t)0;
    idx_t r = n % A081748_PERIOD;
    if (r == 0) r = A081748_PERIOD;
    return (seq_t)A081748_tab[(int)r];
}
