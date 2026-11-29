#include <stdio.h>

typedef char bool;
const bool true = 1;
const bool false = 0;

typedef struct Edge {
	int x, y, z;
} Edge;

#define MAX_EDGE (int)(2e5)
#define MAX_IDX (int)(2e5)

Edge edges[MAX_EDGE];
int parent[MAX_IDX + 1];
int m, n;

void read_input() {
	scanf("%d %d", &m, &n);
	for (int i = 0; i < n; ++i) {
		scanf("%d %d %d", &edges[i].x, &edges[i].y, &edges[i].z);
	}
	return;
}

bool is_exit_code() {
	return m == 0 && n == 0;
}

int cost_asc(const void* a, const void* b) {
	const Edge* ea = (const Edge*)a;
	const Edge* eb = (const Edge*)b;

	if (ea->z < eb->z) {
		return -1;
	} else if (ea->z > eb->z) {
		return 1;
	} else {
		return 0;
	}
}

void init() {
	for (int i = 0; i < m; ++i) {
		parent[i] = i;
	}
	qsort(edges, n, sizeof(Edge), cost_asc);
	return;
}

int find(int x) {
	if (parent[x] == x) {
		return x;
	} else {
		return parent[x] = find(parent[x]);
	}
}

bool is_merge_able(int x, int y) {
	x = find(x);
	y = find(y);

	if (x != y) {
		parent[y] = x;
		return true;
	} else {
		return false;
	}
}

void solve() {
	init();

	int standard_sum = 0;
	for (int i = 0; i < n; ++i) {
		standard_sum += edges[i].z;
	}

	int mst_ans = 0;
	int merged_cnt = 1; // m이 되면 모두 합쳐진 것이니 종료
	for (int i = 0; i < n && merged_cnt < m; ++i) {
		if (is_merge_able(edges[i].x, edges[i].y) == true) {
			mst_ans += edges[i].z;
			merged_cnt += 1;
		}
	}

	// printf("Standard sum: %d, MST sum: %d\n", standard_sum, mst_ans);
	printf("%d\n", standard_sum - mst_ans);
	return;
}

int main() {
	while (true) {
		read_input();
		if (is_exit_code() == true) {
			break;
		}

		solve();
	}
	return 0;
}