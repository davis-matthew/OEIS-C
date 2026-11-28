/*
 * A116585  An interleaving of three sequences: a(3n) = A000045(3n) =
 *          A014445(n). a(3n+1) = A000931(3n+5) = A052921(n). a(3n+2) =
 *          A003269(3n-1).
 * https://oeis.org/A116585
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(3n) = Fibonacci(3n); a(3n+1) = A000931(3n+5), where A000931(k)
 *            = A000931(k-2) + A000931(k-3) with A000931(0)=1,
 *            A000931(1)=A000931(2)=0; a(3n+2) = A003269(3n+2), where
 *            A003269(k) = A003269(k-1) + A003269(k-4) with A003269(0)=0,
 *            A003269(1..3)=1
 * Range:     u8 n <= 14, u16 n <= 26, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A116585_fib(idx_t n)
{
    seq_t x = 0, y = 1;
    for (idx_t i = 0; i < n; i++) {
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return x;
}

static seq_t A116585_pad(idx_t n)
{
    if (n == 0) return 1;
    if (n == 1 || n == 2) return 0;
    seq_t p3 = 1, p2 = 0, p1 = 0, c = 0;
    for (idx_t i = 3; i <= n; i++) {
        c = p2 + p3;
        p3 = p2;
        p2 = p1;
        p1 = c;
    }
    return c;
}

static seq_t A116585_b(idx_t n)
{
    if (n == 0) return 0;
    if (n <= 4) return 1;
    /* w0..w3 = b(k-4), b(k-3), b(k-2), b(k-1) */
    seq_t w0 = 0, w1 = 1, w2 = 1, w3 = 1;
    seq_t c = 1;
    for (idx_t k = 4; k <= n; k++) {
        c = w3 + w0;
        w0 = w1;
        w1 = w2;
        w2 = w3;
        w3 = c;
    }
    return c;
}

seq_t a(idx_t n)
{
    idx_t m = n / 3;
    idx_t r = n % 3;
    if (r == 0) return A116585_fib(3 * m);
    if (r == 1) return A116585_pad(3 * m + 5);
    return A116585_b(3 * m + 2);
}
