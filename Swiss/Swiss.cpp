#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define REP(i, n) for (int i = 0; (i) < (int)(n); ++(i))
#define REP_FROM(i, l, r) for (int i = (l); i < (int)(r); ++i)

/* 
麻雀のスイス式ドローを組むプログラム
4N人を4人N卓に分けることを考える。
なるべく以前同じ卓になった人と一緒の卓にならないようにしながら、
卓内の現在のポイントの差が小さくなるようにしたい。
*/

int penalty = 1000;

double team_cost(const vector<pair<int,int>>& team, const vector<string>& s){
    double ave = 0;
    for(auto [v,w] : team) ave += v;
    ave /= 4.0;

    double score_dif = 0;
    for(auto [v,w] : team) score_dif += abs(v-ave);

    REP(i,4) REP_FROM(j,i+1,4){
        if(s[team[i].second][team[j].second] == '1') score_dif += penalty;
    }
    return score_dif;
}

double total_cost(const vector<vector<pair<int,int>>>& teams, const vector<string>& s){
    double res = 0;
    for(const auto& t : teams) res += team_cost(t, s);
    return res;
}

int main(){
    int n; // チーム数
    cout << "チーム数 n = ";
    cin >> n;

    int N = 4 * n; // 人数
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<> score_dist(-100, 100);

    // スコア a を生成 {score, id}
    vector<pair<int,int>> a(N);
    REP(i,N) a[i] = {score_dist(rng), i};

    // 過去同チーム情報 s を生成
    vector<string> s(N,string(N,'0'));
    uniform_real_distribution<> prob(0,1);
    double p = 0.3;
    REP(i,N) REP_FROM(j,i+1,N){
        if(prob(rng) < p){
            s[i][j] = s[j][i] = '1';
        }
    }

    //初期解
    sort(a.begin(),a.end());
    vector<vector<pair<int,int>>> teams(n);
    REP(i,n) REP(j,4) teams[i].push_back(a[4*i+j]);
    double now_score = total_cost(teams,s);

    cout << fixed << setprecision(2);
    cerr << "初期スコア = " << now_score << "\n";

    // 焼きなまし法
    double start_temp = 10000, end_temp = 1;
    int ITER = 500000;
    uniform_real_distribution<> urd(0,1);

    vector<vector<pair<int,int>>> best_teams = teams;
    double best_score = now_score;

    REP(step, ITER){
        double T = start_temp * pow(end_temp/start_temp, (double)step/ITER);

        // ランダムに2チームを選んで1人ずつ交換
        int ti = rng()%n, tj = rng()%n;
        if(ti == tj) continue;
        int pi = rng()%4, pj = rng()%4;

        auto new_teams = teams;
        swap(new_teams[ti][pi], new_teams[tj][pj]);

        double new_score = now_score
            - team_cost(teams[ti], s) - team_cost(teams[tj], s)
            + team_cost(new_teams[ti], s) + team_cost(new_teams[tj], s);

        double delta = new_score - now_score;
        if(delta < 0 || urd(rng) < exp(-delta/T)){
            teams.swap(new_teams);
            now_score = new_score;
            if(now_score < best_score){
                best_score = now_score;
                best_teams = teams;
            }
        }
    }

    // 結果出力
    cout << "最終スコア: " << best_score << "\n";
    REP(i,n){
        cout << "team " << i << ":";
        for(auto [v,w] : best_teams[i]) cout << " (id=" << w << ",point=" << v << ")";
        cout << "\n";
    }
}
