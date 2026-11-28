/*
 * A376917  Starting from Goldbach decomposition of 10 = p + q = 5 + 5, 12 = 7
 *          + 5, and 14 = 7 + 7, a(n) is the first number in A001057 such that
 *          if 2n - 6 = p + q, 2n = p' + q', where p' = p + 6 * a(n) and q' =
 *          2n - q' are both primes.
 * https://oeis.org/A376917
 *
 * Offset:    8    (a(8) is the first term)
 * Keywords:  sign, easy
 * Formula:   p_8=5, p_9=p_10=7; p_m is the p' of index m-3; a(m) = first term
 *            v of A001057 (0,1,-1,2,-2,...) with p'=p_m+6v and 2m-p' both
 *            prime; found by search
 * Range:     i8 n <= 91, i16 n <= 91, i32 n <= 91, i64 n <= 91, i128 n <= 91,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A376917_isp(long long x)
{
	if (x < 2) return false;
	if (x % 2 == 0) return x == 2;
	for (long long d = 3; d * d <= x; d += 2)
		if (x % d == 0) return false;
	return true;
}

static long long A001057_a(long long k)
{
	if (k % 2 == 0) return -(k / 2);
	return (k + 1) / 2;
}

seq_t a(idx_t n)
{
	long long N = (long long)n;
	long long m = 8 + ((N - 8) % 3);
	long long p = (m == 8) ? 5 : 7;
	long long res = 0;
	for (;;) {
		long long found = 0, pp = p;
		bool ok = false;
		for (long long k = 0; k < 4 * m + 20; k++) {
			long long v = A001057_a(k);
			long long pc = p + 6 * v;
			if (A376917_isp(pc) && A376917_isp(2 * m - pc)) {
				found = v;
				pp = pc;
				ok = true;
				break;
			}
		}
		if (!ok) { found = 0; pp = p; }
		if (m == N) { res = found; break; }
		p = pp;
		m += 3;
	}
	return (seq_t)res;
}
