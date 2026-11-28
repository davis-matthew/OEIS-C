/*
 * A328473  a(n) = A276156(n) - A002110(A007814(n)).
 * https://oeis.org/A328473
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A276156(A129760(n)) = A276156(n AND (n-1)); A276156 reads
 *            binary digits of n as primorial-base digits (primorial(0)=1,
 *            primorial(i)=prod of first i primes)
 * Range:     u8 n <= 32, u16 n <= 128, u32 n <= 1024, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A328473_prim[65];
static int A328473_init = 0;

seq_t a(idx_t n) {
    if (!A328473_init) {
        static const unsigned primes[64] = {
            2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,
            59,61,67,71,73,79,83,89,97,101,103,107,109,113,
            127,131,137,139,149,151,157,163,167,173,179,181,
            191,193,197,199,211,223,227,229,233,239,241,251,
            257,263,269,271,277,281,283,293,307,311
        };
        A328473_prim[0] = (seq_t)1;
        for (int i = 1; i <= 64; ++i)
            A328473_prim[i] = A328473_prim[i-1] * (seq_t)primes[i-1];
        A328473_init = 1;
    }
    if (n == 0) return (seq_t)0;
    idx_t m = n & (n - 1);
    seq_t result = (seq_t)0;
    int pos = 0;
    while (m != 0) {
        if (m & 1)
            result += A328473_prim[pos];
        m >>= 1;
        ++pos;
    }
    return result;
}
