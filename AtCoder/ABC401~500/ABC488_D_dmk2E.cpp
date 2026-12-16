/*アルゴリズムと工夫点(Moving Rooms/CPU: 36 ms Memory: 19280 KB  Length: 951 B)
ダブリングで解く．
各部屋を頂点とし，1回の操作による人の移動を有向辺で表したグラフは functional graph となる．
一つの部屋に複数の人が集合した時，その後の操作により，その人の集合に含まれる人数は増えることはあっても減ることは無い．
各集合に含まれる人数が変化しなくなる最小の操作回数は N 回であるため，N回操作した状態にて，
各集合の人数を元に，整数の組の数を計算すればよい．

ある頂点から N 回操作を行った後の終着点は，ダブリングを用いることで高速に求められる．
この情報を元に，(N 回操作を行った後の各部屋に居る人数) = (各集合の人数) を求めればよい．

最悪計算量は，O(N * log2(N)) < 10 ^ 7 となり，高速．
*/
#include<iostream>
#include<vector>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int n;

int main(){
    int i, j;

    scanf("%d", &n);
    vector<vector<int> > dp(1, vector<int>(n));
    rep(i, n){
        scanf("%d", &dp[0][i]);
        dp[0][i]--;
    }

    j = 1;
    while(1){
        vector<int>& last_to = dp.back();

        vector<int> now_to(n);
        rep(i, n)now_to[i] = last_to[last_to[i]];
        dp.push_back(now_to);

        if(j >= n / 2)break;
        j *= 2;
        i++;
    }

    vector<int> final_cnt(n, 0);
    rep(i, n){
        int now = i;
        rep(j, dp.size())
            if((n >> j) & 1)now = dp[j][now];
        
        final_cnt[now]++;
    }

    ll ans = 0;
    rep(i, n)ans += ((ll)final_cnt[i] * (final_cnt[i] - 1)) / 2;
    printf("%lld\n", ans);
    return 0;
}