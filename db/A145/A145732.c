/*
 * A145732  Terms in A003325 which are sum of two subsequent terms in A003325.
 * https://oeis.org/A145732
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) = n-th s in A003325 with s =
 *            A003325(k)+A003325(k+1) for some k; sorted sums of two cubes,
 *            binary search, enlarging bound
 * Range:     u8 n <= 1, u16 n <= 11, u32 n <= 31, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int a145732_cmp(const void *p, const void *q) {
	uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
	return (x > y) - (x < y);
}

static uint64_t *a145732_res = NULL;
static uint64_t a145732_cnt = 0;

static void a145732_build(uint64_t X) {
	uint64_t B = 1, i, j, cap = 0, cnt = 0, u = 0;
	uint64_t *v;
	uint64_t lo, hi, mid, s, k;
	uint64_t *r;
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
			uint64_t t = i3 + j * j * j;
			if (t > X) break;
			v[cnt++] = t;
		}
	}
	qsort(v, (size_t)cnt, sizeof(uint64_t), a145732_cmp);
	for (i = 0; i < cnt; i++)
		if (u == 0 || v[i] != v[u - 1]) v[u++] = v[i];
	cnt = u;
	r = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));
	k = 0;
	for (i = 0; i + 1 < cnt; i++) {
		s = v[i] + v[i + 1];
		if (s > v[cnt - 1]) break;
		lo = i + 2;
		hi = cnt;
		while (lo < hi) {
			mid = lo + (hi - lo) / 2;
			if (v[mid] < s) lo = mid + 1; else hi = mid;
		}
		if (lo < cnt && v[lo] == s) r[k++] = s;
	}
	free(v);
	free(a145732_res);
	a145732_res = r;
	a145732_cnt = k;
}

seq_t a(idx_t n) {
	if (n == 0) return 0;
	if (n > a145732_cnt) {
		uint64_t X = (uint64_t)1 << 20;
		for (;;) {
			a145732_build(X);
			if (a145732_cnt >= n) break;
			if (X >= ((uint64_t)1 << 50)) return 0;
			X *= 4;
		}
	}
	return (seq_t)a145732_res[n - 1];
}
