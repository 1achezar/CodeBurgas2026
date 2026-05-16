#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Item
{
    long long w;
    long long v;
};

struct BonusGroup
{
    vector<int> items;
    long long bonus;
};

int N, T;
long long W;
vector<Item> items;
vector<vector<int>> conflicts;
vector<BonusGroup> bonuses;
vector<vector<int>> bonuses_ending_at;
vector<bool> chosen;

vector<long long> suffix_val;
vector<long long> suffix_bonus;
long long max_val = 0;

void dfs(int idx, long long current_weight, int current_count, long long current_value)
{
    if (current_weight > W || current_count > T) return;

    if (current_value + suffix_val[idx] + suffix_bonus[idx] <= max_val) return;

    if (idx == N)
    {
        if (current_value > max_val)
        {
            max_val = current_value;
        }
        return;
    }

    chosen[idx] = false;
    long long bonus_donottake = 0;

    for (int bg_idx : bonuses_ending_at[idx])
    {
        bool all_chosen = true;

        for (int item : bonuses[bg_idx].items)
        {
            if (!chosen[item])
            {
                all_chosen = false;
                break;
            }
        }

        if (all_chosen) bonus_donottake += bonuses[bg_idx].bonus;
    }

    dfs(idx + 1, current_weight, current_count, current_value + bonus_donottake);

    bool can_take = true;

    for (int prev : conflicts[idx])
    {
        if (prev < idx && chosen[prev])
        {
            can_take = false;
            break;
        }
    }

    if (can_take)
    {
        chosen[idx] = true;

        long long bonus_take = 0;

        for (int bg_idx : bonuses_ending_at[idx])
        {
            bool all_chosen = true;

            for (int item : bonuses[bg_idx].items)
            {
                if (!chosen[item])
                {
                    all_chosen = false;
                    break;
                }
            }

            if (all_chosen) bonus_take += bonuses[bg_idx].bonus;
        }

        dfs(
            idx + 1,
            current_weight + items[idx].w,
            current_count + 1,
            current_value + items[idx].v + bonus_take
        );

        chosen[idx] = false;
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> W >> N >> T)) return 0;

    items.resize(N);

    for (int i = 0; i < N; ++i)
    {
        cin >> items[i].w >> items[i].v;
    }

    int K;
    cin >> K;

    conflicts.resize(N);

    for (int i = 0; i < K; ++i)
    {
        int u, v;
        cin >> u >> v;

        u--;
        v--;

        conflicts[u].push_back(v);
        conflicts[v].push_back(u);
    }

    int M;
    cin >> M;

    bonuses.resize(M);
    bonuses_ending_at.resize(N);

    for (int i = 0; i < M; ++i)
    {
        int k;
        cin >> k;

        bonuses[i].items.resize(k);

        int max_idx = -1;

        for (int j = 0; j < k; ++j)
        {
            cin >> bonuses[i].items[j];

            bonuses[i].items[j]--;

            if (bonuses[i].items[j] > max_idx)
            {
                max_idx = bonuses[i].items[j];
            }
        }

        cin >> bonuses[i].bonus;

        if (max_idx >= 0 && max_idx < N)
        {
            bonuses_ending_at[max_idx].push_back(i);
        }
    }

    suffix_val.assign(N + 1, 0);

    for (int i = N - 1; i >= 0; --i)
    {
        suffix_val[i] = suffix_val[i + 1] + items[i].v;
    }

    suffix_bonus.assign(N + 1, 0);

    for (int i = N - 1; i >= 0; --i)
    {
        suffix_bonus[i] = suffix_bonus[i + 1];

        for (int bg_idx : bonuses_ending_at[i])
        {
            suffix_bonus[i] += bonuses[bg_idx].bonus;
        }
    }

    chosen.assign(N, false);

    dfs(0, 0, 0, 0);

    cout << max_val << "\n";

    return 0;
}