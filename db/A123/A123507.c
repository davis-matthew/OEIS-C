/*
 * A123507  Lengths of bit runs in A123506.
 * https://oeis.org/A123507
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the (n-1)-th maximal run of equal bits in
 *            A123506, where A123506(k) = 1 iff floor(t*log(k)/Pi) is odd (t =
 *            21.022039639... = Im of 2nd Riemann zero), A123506(2)=0.
 *            Computed by locating the run boundaries ceil(exp(m*Pi/t))
 * Range:     u8 n <= 41, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include <stdbool.h>

static unsigned long long A123507_bound(unsigned m, long double c)
{
    long double v = ceill(expl((long double)m * c));
    return (unsigned long long)v;
}

seq_t a(idx_t n)
{
    if (n < 2)
        return 0;
    const long double PI = 3.14159265358979323846264338327950288L;
    const long double t = 21.0220396387091453581071669122406L;
    const long double c = PI / t;
    unsigned long long target = (unsigned long long)(n - 1);
    unsigned long long count = 0;
    unsigned long long runlen = 0;
    unsigned run_parity = 0;
    bool have = false;
    unsigned m = 4;
    unsigned long long lo = A123507_bound(m, c);
    for (;; m++) {
        unsigned long long hi = A123507_bound(m + 1, c);
        unsigned long long len = hi - lo;
        lo = hi;
        if (len == 0)
            continue;
        unsigned par = m & 1u;
        if (!have) {
            have = true;
            run_parity = par;
            runlen = len;
        } else if (par == run_parity) {
            runlen += len;
        } else {
            count++;
            if (count == target)
                return (seq_t)runlen;
            run_parity = par;
            runlen = len;
        }
    }
}
