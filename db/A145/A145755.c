/*
 * A145755  Terms in A003325 which are sum of three subsequent terms in
 *          A003325.
 * https://oeis.org/A145755
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) = n-th term t of A003325 with t =
 *            A003325(k)+A003325(k+1)+A003325(k+2) for some k; sorted sums of
 *            two positive cubes are built up to a bound X (doubled until
 *            enough terms), then each consecutive triple sum is looked up by
 *            binary search
 * Range:     u8 none, u16 n <= 6, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int a145755_cmp(const void *p, const void *q) {
	uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
	return (x > y) - (x < y);
}

static uint64_t *a145755_res = NULL;
static idx_t a145755_cnt = 0;

static void a145755_build(uint64_t X) {
	uint64_t B = 1, i, j, cap = 0, cnt = 0, u = 0;
	uint64_t *v;
	while ((B + 1) * (B + 1) * (B + 1) <= X) B++;
	for (i = 1; i <= B; i++) {
		uint64_t i3 = i * i * i;
		if (2 * i3 > X) break;
		for (j = i; j <= B; j++) {
			if (i3 + j * j * j > X) break;
			cap++;
		}
	}
	v = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
	for (i = 1; i <= B; i++) {
		uint64_t i3 = i * i * i;
		if (2 * i3 > X) break;
		for (j = i; j <= B; j++) {
			uint64_t s = i3 + j * j * j;
			if (s > X) break;
			v[cnt++] = s;
		}
	}
	qsort(v, (size_t)cnt, sizeof(uint64_t), a145755_cmp);
	for (i = 0; i < cnt; i++)
		if (u == 0 || v[i] != v[u - 1]) v[u++] = v[i];
	cnt = u;

	{
		uint64_t *r = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));
		uint64_t rc = 0;
		for (i = 0; i + 2 < cnt; i++) {
			uint64_t s = v[i] + v[i + 1] + v[i + 2];
			uint64_t lo = i + 2, hi = cnt;
			if (s > X) break;
			while (lo < hi) {
				uint64_t mid = lo + (hi - lo) / 2;
				if (v[mid] < s) lo = mid + 1; else hi = mid;
			}
			if (lo < cnt && v[lo] == s) r[rc++] = s;
		}
		free(a145755_res);
		a145755_res = r;
		a145755_cnt = (idx_t)rc;
	}
	free(v);
}

seq_t a(idx_t n) {
	if (n == 0) return 0;
	if (n > a145755_cnt) {
		uint64_t X = (uint64_t)1 << 22;
		for (;;) {
			a145755_build(X);
			if (a145755_cnt >= n) break;
			X *= 2;
		}
	}
	return (seq_t)a145755_res[n - 1];
}
