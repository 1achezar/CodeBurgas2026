#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Candy
{
    int id;
    int w, v, c, t;
};

int N, B, D, K, P1, P2, P3;
vector<Candy> candies;

int max_value = -1e9;
int best_remaining_budget = -1;

bool check_time_constraint(const Candy& a, const Candy& b)
{
    return abs(a.t - b.t) <= D;
}

void solve(int current_budget, const vector<Candy>& current_selection, vector<bool>& visited)
{
    int current_size = current_selection.size();

    if (current_size >= 1)
    {
        bool valid_cycle = true;
        int cycle_penalties = 0;

        if (current_size > 1)
        {
            const Candy&first = current_selection.front();
            const Candy&last = current_selection.back();

            if (!check_time_constraint(last, first))
            {
                valid_cycle = false;
            }

            if (last.c == first.c)
            {
                cycle_penalties += P1;
            }

            if (abs(last.w - first.w) > K)
            {
                cycle_penalties += P2;
            }
        }

        if (valid_cycle)
        {
            int total_v = 0;
            for (const auto&candy : current_selection) {
                total_v += candy.v;
            }

            int p3_penalties = 0;
            for (size_t i = 0; i < current_selection.size(); ++i)
            {
                for (size_t j = i + 1; j < current_selection.size(); ++j)
                {
                    if (current_selection[i].c == current_selection[j].c)
                    {
                        p3_penalties += P3;
                    }
                }
            }

            int final_score = total_v - cycle_penalties - p3_penalties;

            if (final_score > max_value)
            {
                max_value = final_score;
                best_remaining_budget = current_budget;
            }
            else if (final_score == max_value)
            {
                if (current_budget > best_remaining_budget)
                {
                    best_remaining_budget = current_budget;
                }
            }
        }
    }

    for (int i = 0; i < N; ++i)
    {
        if (!visited[i])
        {
            const Candy&next_candy = candies[i];

            if (current_budget < next_candy.w) continue;

            int current_p1 = 0;
            int current_p2 = 0;

            if (current_size > 0)
            {
                const Candy&last_candy = current_selection.back();

                if (!check_time_constraint(last_candy, next_candy)) continue;

                if (last_candy.c == next_candy.c)
                {
                    current_p1 = P1;
                }

                if (abs(last_candy.w - next_candy.w) > K)
                {
                    current_p2 = P2;
                }
            }

            visited[i] = true;
            vector<Candy> next_selection = current_selection;
            next_selection.push_back(next_candy);

            solve(current_budget - next_candy.w, next_selection, visited);

            visited[i] = false;
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> N >> B >> D >> K >> P1 >> P2 >> P3)) return 0;

    candies.resize(N);
    for (int i = 0; i < N; ++i)
    {
        candies[i].id = i;
        cin >> candies[i].w >> candies[i].v >> candies[i].c >> candies[i].t;
    }

    vector<bool> visited(N, false);
    vector<Candy> current_selection;

    solve(B, current_selection, visited);

    cout << max_value << " " << best_remaining_budget << "\n";

    return 0;
}