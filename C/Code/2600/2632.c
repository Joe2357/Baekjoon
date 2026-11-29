#include <stdio.h>

#define MAX_SIZE 1000

int pizza_a[MAX_SIZE];
int pizza_b[MAX_SIZE];
int target;
int m, n;

int pizza_sums_a[MAX_SIZE * 2 + 1];
int pizza_sums_b[MAX_SIZE * 2 + 1];

int pizza_candidate_cnt_a[MAX_SIZE * MAX_SIZE + 1];
int pizza_candidate_cnt_b[MAX_SIZE * MAX_SIZE + 1];

void read_input() {
	scanf("%d", &target);
	scanf("%d %d", &m, &n);
	for (int i = 0; i < m; ++i) {
		scanf("%d", &pizza_a[i]);
	}
	for (int i = 0; i < n; ++i) {
		scanf("%d", &pizza_b[i]);
	}
	return;
}

void preprocess(int* pizza, int size, int* prefix_sum, int* pizza_candidate_cnt) {
	// 누적합 정의
	prefix_sum[0] = 0;
	for (int i = 0; i < size * 2; ++i) {
		prefix_sum[i + 1] = prefix_sum[i] + pizza[i % size];
	}

	pizza_candidate_cnt[0] = 1; // 길이가 0인 부분수열의 합은 0, 1개 존재

	// 같은 피자를 2판 이어붙여서, 길이가 size 이하인 모든 부분수열의 합을 구해야함
	// pizza_candidate_cnt[t] = 크기가 t인 부분수열(합 기준)의 갯수 (원형 피자 고려)
	for (int len = 1; len < size; ++len) {
		for (int start = 0; start < size; ++start) {
			int sum = prefix_sum[start + len] - prefix_sum[start];
			pizza_candidate_cnt[sum] += 1;
		}
	}
	pizza_candidate_cnt[prefix_sum[size * 2 - 1] - prefix_sum[size - 1]] += 1; // 전체 크기 피자는 따로 계산

	return;
}

int main() {
	read_input();
	preprocess(pizza_a, m, pizza_sums_a, pizza_candidate_cnt_a);
	preprocess(pizza_b, n, pizza_sums_b, pizza_candidate_cnt_b);

	int ans = 0;
	for (int i = 0; i <= MAX_SIZE * MAX_SIZE; ++i) {
		if (i <= target && target - i <= MAX_SIZE * MAX_SIZE) {
			ans += (pizza_candidate_cnt_a[i] * pizza_candidate_cnt_b[target - i]);
		}
	}
	printf("%d", ans);
	return 0;
}