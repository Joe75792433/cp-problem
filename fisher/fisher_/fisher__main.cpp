#include <cmath>
#include <iostream>
#include <numeric>
#include <queue>
#include <vector>
#include <atcoder/modint>

using namespace std;
using mint = atcoder::modint998244353;

int main() {
    int N, M, L;
    cin >> N >> M >> L;
    vector<int> A(N + 2);
    A[0] = 0;
    A[N + 1] = L;
    for (int i = 1; i <= N; ++i) {
        cin >> A[i];
    }

    vector<int> add_v(N + 1);  // 座標 A[i] < y < A[i+1] に追加するマシンの数
    int add_sum;  // 追加するマシン数の合計
    // 二分探索
    double low = 0, high = 1.0 * L * L;
    while (true) {
        double mid = (low + high) / 2;  // M 回目に追加するときの I の減少量
        for (int i = 0; i < N + 1; ++i) {
            int low_2 = -1, high_2 = M + 1;
            while (high_2 - low_2 > 1) {
                int k = (low_2 + high_2) / 2;  // k 個追加する
                double diff;  // k 個から k+1 個にするときの I の減少量
                if (i == 0 || i == N) {
                    diff = pow(A[i + 1] - A[i], 2) / ((2.0 * k + 1) * (2.0 * k + 3));
                } else {
                    diff = pow(A[i + 1] - A[i], 2) / (4.0 * (k + 1) * (k + 2));
                }
                if (diff < mid) {
                    high_2 = k;  // k は求めたい値と同じか大きい
                } else {
                    low_2 = k;  // k は求めたい値よりも小さい
                }
            }
            add_v[i] = high_2;
        }

        long long tmp_sum = accumulate(add_v.begin(), add_v.end(), 0LL);
        if (M - N <= tmp_sum && tmp_sum <= M) {
            add_sum = int(tmp_sum);
            break;
        } else if (tmp_sum < M - N) {
            high = mid;  // mid は大きすぎる
        } else {
            low = mid;  // mid は小さすぎる
        }
    }
    // 貪欲法
    priority_queue<pair<double, int>> pq;
    for (int i = 0; i < N + 1; ++i) {
        if (i == 0 || i == N) {
            pq.emplace(pow(A[i + 1] - A[i], 2) / ((2.0 * add_v[i] + 1) * (2.0 * add_v[i] + 3)), i);
        } else {
            pq.emplace(pow(A[i + 1] - A[i], 2) / (4.0 * (add_v[i] + 1) * (add_v[i] + 2)), i);
        }
    }
    while (add_sum < M) {
        auto [diff, i] = pq.top();
        pq.pop();
        ++add_v[i];
        ++add_sum;
        if (i == 0 || i == N) {
            pq.emplace(pow(A[i + 1] - A[i], 2) / ((2.0 * add_v[i] + 1) * (2.0 * add_v[i] + 3)), i);
        } else {
            pq.emplace(pow(A[i + 1] - A[i], 2) / (4.0 * (add_v[i] + 1) * (add_v[i] + 2)), i);
        }
    }

    // 答えを計算する
    mint ans = 0;
    for (int i = 0; i < N + 1; ++i) {
        mint tmp_1 = mint(1) * (A[i + 1] - A[i]) * (A[i + 1] - A[i]);
        mint tmp_2;
        if (i == 0 || i == N) {
            tmp_2 = mint(2) * (2 * add_v[i] + 1);
        } else {
            tmp_2 = mint(4) * (add_v[i] + 1);
        }
        ans += tmp_1 / tmp_2;
    }
    ans /= L;

    cout << ans.val() << '\n';
}
