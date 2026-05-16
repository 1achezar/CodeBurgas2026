#include <bits/stdc++.h>

using namespace std;





int N, M, Cap, T, K;

int ci[20], ti[20];



struct Edge { int to, t, L, R; };

vector<Edge> adj[20];



int min_travel[50][20][20];

const int INF = 1e9;



void precompute_travel()
{

    int maxEl = min(T + 2 * K + 1, 900);



    for (int p = 0; p < K; p++)
    {

        for (int src = 0; src < N; src++)
        {

            vector<int> dist(N, INF);

            dist[src] = 0;

            vector<vector<int>> d(N, vector<int>(maxEl +1, INF));

    d[src][0] = 0;



    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;

    pq.push({ 0, src, 0});



    while (!pq.empty())
    {

        auto[cost, u, el] = pq.top(); pq.pop();

        if (d[u][el] < cost) continue;

        dist[u] = min(dist[u], el);



        if (el + 1 <= maxEl && d[u][el + 1] > el + 1)
        {

            d[u][el + 1] = el + 1;

            pq.push({ el + 1, u, el + 1});

        }



        int phase = (p + el) % K;

        for (auto & e : adj[u])
        {

            if (e.L <= phase && phase <= e.R)
            {

                int nel = el + e.t;

                if (nel <= maxEl && d[e.to][nel] > nel)
                {

                    d[e.to][nel] = nel;

                    pq.push({ nel, e.to, nel});

    }

}

}

}



for (int dst = 0; dst < N; dst++)

    min_travel[p][src][dst] = dist[dst];

}

}

}



int seeds_mask[1 << 18];



int main()
{

    ios::sync_with_stdio(false);

    cin.tie(nullptr);



    cin >> N >> M >> Cap >> T >> K;

    for (int i = 0; i < N; i++) cin >> ci[i] >> ti[i];



    for (int i = 0; i < M; i++)
    {

        int a, b, t, L, R;

        cin >> a >> b >> t >> L >> R;

        a--; b--;

        adj[a].push_back({ b, t, L, R});

    adj[b].push_back({ a, t, L, R});

}



int sz = 1 << N;

seeds_mask[0] = 0;

for (int mask = 1; mask < sz; mask++)
{

    int bit = __builtin_ctz(mask);

    seeds_mask[mask] = seeds_mask[mask ^ (1 << bit)] + ci[bit];

}



precompute_travel();



vector<vector<int>> min_ret(K, vector<int>(sz, INF));



for (int p = 0; p < K; p++)
{

    vector<vector<int>> tsp(sz, vector<int>(N, INF));

    tsp[0][0] = 0;



    for (int mask = 0; mask < sz; mask++)
    {

        for (int u = 0; u < N; u++)
        {

            if (tsp[mask][u] == INF) continue;

            int el = tsp[mask][u];



            int ret = (u == 0) ? 0 : min_travel[(p + el) % K][u][0];

            if (ret != INF && el + ret <= T)

                min_ret[p][mask] = min(min_ret[p][mask], el + ret);



            for (int j = 0; j < N; j++)
            {

                if (mask & (1 << j)) continue;

                if (seeds_mask[mask] + ci[j] > Cap) continue;

                int tt = min_travel[(p + el) % K][u][j];

                if (tt == INF) continue;

                int nel = el + tt + ti[j];

                if (nel > T) continue;

                int nm = mask | (1 << j);

                if (tsp[nm][j] > nel)

                    tsp[nm][j] = nel;

            }

        }

    }

}



int full_mask = sz - 1;

vector<vector<int>> dp(sz, vector<int>(K, INF));

dp[0][0] = 0;



for (int mask = 0; mask < sz; mask++)
{

    for (int phase = 0; phase < K; phase++)
    {

        if (dp[mask][phase] == INF) continue;

        int trips = dp[mask][phase];



        int comp = full_mask & ~mask;

        for (int S = comp; S > 0; S = (S - 1) & comp)
        {

            if (min_ret[phase][S] == INF) continue;

            int np = (phase + min_ret[phase][S]) % K;

            int nm = mask | S;

            if (dp[nm][np] > trips + 1)

                dp[nm][np] = trips + 1;

        }

    }

}



int ans = INF;

for (int phase = 0; phase < K; phase++)

    ans = min(ans, dp[full_mask][phase]);



cout << ans << "\n";

return 0;

}