#include <stdio.h>
#include <stdlib.h>

typedef char bool;
const bool true = 1;
const bool false = 0;

typedef struct Card {
	int front, back;
} Card;
typedef struct ListNode {
	int idx;
	struct ListNode* next;
} ListNode;

#define MAX_IDX (int)(1e5 + 1)
const int ROOT = 1;
const int NONE = -1;
const int NO_FLIP = 0;
const int FLIP = 1;

ListNode* tree[MAX_IDX];
Card cards[MAX_IDX];
int dp[MAX_IDX][2]; // dp[node][NO_FLIP] = node를 뒤집지 않았을 때, dp[node][FLIP] = node를 뒤집었을 때
int n;

#define max(a, b) (((a) > (b)) ? (a) : (b))
#define min(a, b) (((a) < (b)) ? (a) : (b))

ListNode* create_node(int idx) {
	ListNode* node = (ListNode*)malloc(sizeof(ListNode));
	node->idx = idx;
	node->next = NULL;
	return node;
}

// 양방향 간선 추가
void add_edge(int u, int v) {
	ListNode* node = create_node(v);
	node->next = tree[u];
	tree[u] = node;

	node = create_node(u);
	node->next = tree[v];
	tree[v] = node;
	return;
}

// 양방향 간선 제거 (부모 노드와 연결된 간선 제거)
void build_tree(int node, int parent) {
	ListNode** curr = &tree[node];

	while (*curr != NULL) {
		if ((*curr)->idx == parent) {
			ListNode* temp = *curr;
			*curr = temp->next;
			free(temp);
		} else {
			build_tree((*curr)->idx, node);
			curr = &((*curr)->next);
		}
	}

	return;
}

void read_input() {
	scanf("%d", &n);
	for (int i = 1; i <= n; ++i) {
		scanf("%d", &cards[i].front);
	}
	for (int i = 1; i <= n; ++i) {
		scanf("%d", &cards[i].back);
	}

	// 간선 정보 입력받기
	for (int i = 1; i < n; ++i) {
		int u, v;
		scanf("%d %d", &u, &v);
		add_edge(u, v);
	}

	// 트리 형태로 만들기
	build_tree(ROOT, NONE);
	return;
}

void init() {
	for (int i = 1; i <= n; ++i) {
		dp[i][NO_FLIP] = dp[i][FLIP] = NONE;
	}
	return;
}

int get_best_sum() {
	int sum = 0;
	for (int i = 1; i <= n; ++i) {
		sum += max(cards[i].front, cards[i].back);
	}
	return sum;
}

int get_flip_count(int node, int parent, bool is_current_node_flipped) {
	if (dp[node][is_current_node_flipped] != NONE) { // 이미 계산된 값이라면
		return dp[node][is_current_node_flipped];
	}

	if (tree[node] == NULL) { // 리프노드라면
		if (is_current_node_flipped == true) {
			return dp[node][FLIP] = (cards[node].back < cards[node].front ? 1 : 0);
		} else {
			return dp[node][NO_FLIP] = (cards[node].front < cards[node].back ? 1 : 0);
		}
	}

	int flip_count = 0; // dp[node][is_current_node_flipped] = 0; // 현재 노드가 뒤집혔는지 여부에 따라 dp 값 초기화

	// 우선 현재 노드가 뒤집혀야하는지 여부 검사
	if (is_current_node_flipped == true) {
		if (cards[node].front > cards[node].back) { // 뒤집어야 함
			flip_count += 1;
			for (ListNode* child = tree[node]; child != NULL; child = child->next) {
				flip_count += get_flip_count(child->idx, node, is_current_node_flipped ^ true);
			}
		} else if (cards[node].front < cards[node].back) { // 안뒤집어야함
			flip_count += 0;
			for (ListNode* child = tree[node]; child != NULL; child = child->next) {
				flip_count += get_flip_count(child->idx, node, is_current_node_flipped ^ false);
			}
		} else { // 자식들을 보고 판단해야함
			int temp_noflip = 0, temp_flip = 0;
			for (ListNode* child = tree[node]; child != NULL; child = child->next) {
				temp_noflip += get_flip_count(child->idx, node, is_current_node_flipped ^ false);
				temp_flip += get_flip_count(child->idx, node, is_current_node_flipped ^ true);
			}
			flip_count += min(temp_flip + 1, temp_noflip);
		}
	} else {
		if (cards[node].front > cards[node].back) { // 안뒤집어야 함
			flip_count += 0;
			for (ListNode* child = tree[node]; child != NULL; child = child->next) {
				flip_count += get_flip_count(child->idx, node, is_current_node_flipped ^ false);
			}
		} else if (cards[node].front < cards[node].back) { // 뒤집어야함
			flip_count += 1;
			for (ListNode* child = tree[node]; child != NULL; child = child->next) {
				flip_count += get_flip_count(child->idx, node, is_current_node_flipped ^ true);
			}
		} else { // 자식들을 보고 판단해야함
			int temp_noflip = 0, temp_flip = 0;
			for (ListNode* child = tree[node]; child != NULL; child = child->next) {
				temp_noflip += get_flip_count(child->idx, node, is_current_node_flipped ^ false);
				temp_flip += get_flip_count(child->idx, node, is_current_node_flipped ^ true);
			}
			flip_count += min(temp_flip + 1, temp_noflip);
		}
	}

	return dp[node][is_current_node_flipped] = flip_count;
}

void solve() {
	// 항상 최고치를 만들어낼 수는 있다.
	printf("%d ", get_best_sum());

	// 문제는, 그걸 얻기 위해 뒤집어야하는 횟수를 구하는 것
	int flip_count = get_flip_count(ROOT, NONE, false);
	printf("%d", flip_count);

	return;
}

int main() {
	read_input();
	init();
	solve();
	return 0;
}