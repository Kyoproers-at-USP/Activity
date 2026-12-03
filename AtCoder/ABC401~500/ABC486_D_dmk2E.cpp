/*アルゴリズムと工夫点(Monsters/CPU: 32 ms Memory: 4108 KB  Length: 822 B)
動的計画法で解く．
下記の DP テーブルを考える．
 dp[i][j] := [1, i) 番目のモンスター達を倒すかどうか選択済みの時，レベル j であった時の最小の消費体力
ここでモンスターを倒した時のレベルの上昇量は 1 であるため，最大でも レベル N までを扱えばよい．
ここで dp[N - 1] を求めれば，N 番目のモンスターを倒すための最小の合計消費体力は，
 min_{j >= L_{N}}(dp[N - 1][j] + P_{N}) 
となり，解ける．
最悪計算量は，O(N ^ 2) < 10 ^ 8 となり，間に合う．
*/
#include<iostream>
#include<vector>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
#define MAX_P (int)(1e9)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int n;

int main(){
    int i, j;

    scanf("%d", &n);
    vector<ll> l(n), p(n);
    rep(i, n)scanf("%lld%lld", &l[i], &p[i]);

    const ll INF = ((ll)MAX_P) * (n + 1) + 1;
    vector<ll> dp(n + 1, INF);
    dp[1] = 0;
    rep(i, n - 1){
        vector<ll> nxt = dp;
        rep(j, n + 1)if(j >= l[i] && dp[j] != INF)
            nxt[j + 1] = min(nxt[j + 1], dp[j] + p[i]);
        
        swap(dp, nxt);
    }

    ll ans = INF;
    rep(j, n + 1)if(j >= l[n - 1] && dp[j] != INF)
        ans = min(ans, dp[j] + p[n - 1]);
    printf("%lld\n", ans == INF ? -1 : ans);
    return 0;
}