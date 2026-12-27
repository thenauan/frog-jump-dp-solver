#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>

using namespace std;

const int INF = 1e9;

int main() {
    // acelera o fluxo de entrada e saida pra nao tomar time limit no vpl
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;
    long long m;
    if (!(cin >> n >> m >> k)) return 0;

    vector<long long> p(n + 2);
    p[0] = 1;
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
    }
    p[n + 1] = m;

    long long x, y;
    cin >> x >> y;

    // matriz dp: linha = pedra atual, coluna = quantos saltos longos seguidos o sapo deu
    vector<vector<int>> dp(n + 2, vector<int>(k + 1, INF));
    vector<int> min_global(n + 2, INF); 
    
    dp[0][0] = 0;
    min_global[0] = 0;

    // deques pra guardar as melhores opcoes de pulo nas janelas de distancia (sliding window)
    deque<int> dq_short;
    dq_short.push_back(0);

    vector<deque<int>> dq_long(k + 1);
    dq_long[0].push_back(0);

    for (int i = 1; i <= n + 1; i++) {
        // tira da frente da fila as pedras que ficaram longe demais pro salto curto
        while (!dq_short.empty() && p[i] - p[dq_short.front()] > x) {
            dq_short.pop_front();
        }
        if (!dq_short.empty()) {
            dp[i][0] = min_global[dq_short.front()] + 1;
        }

        // faz o mesmo pros saltos longos, mas iterando pelo nivel de exaustao das perninhas
        for (int j = 1; j <= k; j++) {
            while (!dq_long[j - 1].empty() && p[i] - p[dq_long[j - 1].front()] > y) {
                dq_long[j - 1].pop_front();
            }
            if (!dq_long[j - 1].empty()) {
                int prev_idx = dq_long[j - 1].front();
                if (dp[prev_idx][j - 1] != INF) {
                    dp[i][j] = dp[prev_idx][j - 1] + 1;
                }
            }
        }

        for (int j = 0; j <= k; j++) {
            min_global[i] = min(min_global[i], dp[i][j]);
        }

        // mantem as filas estritamente crescentes (tira os piores resultados do final)
        if (min_global[i] != INF) {
            while (!dq_short.empty() && min_global[dq_short.back()] >= min_global[i]) {
                dq_short.pop_back();
            }
            dq_short.push_back(i);
        }

        for (int j = 0; j <= k; j++) {
            if (dp[i][j] != INF) {
                while (!dq_long[j].empty() && dp[dq_long[j].back()][j] >= dp[i][j]) {
                    dq_long[j].pop_back();
                }
                dq_long[j].push_back(i);
            }
        }
    }

    // se o custo continuou infinito, o sapo caiu na agua
    if (min_global[n + 1] >= INF) {
        cout << -1 << "\n";
    } else {
        cout << min_global[n + 1] << "\n";
    }

    return 0;
}
