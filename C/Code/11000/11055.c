#include <stdio.h>

#define MAX_IDX 1000

int arr[MAX_IDX];
int n;
int dp[MAX_IDX];

#define max(a, b) (((a) > (b)) ? (a) : (b))

void read_input() {
	scanf("%d", &n);
	for (int i = 0; i < n; ++i) {
		scanf("%d", &arr[i]);
	}
	return;
}

int solve() {
	dp[0] = arr[0];
	int ans = dp[0];

	for (int i = 1; i < n; ++i) {
		for (int j = 0; j < i; ++j) {
			if (arr[i] > arr[j]) {
				dp[i] = max(dp[i], dp[j]);
			}
		}
		dp[i] += arr[i];
		ans = max(ans, dp[i]);
	}

	return ans;
}

int main() {
	read_input();
	printf("%d", solve());
	return 0;
}