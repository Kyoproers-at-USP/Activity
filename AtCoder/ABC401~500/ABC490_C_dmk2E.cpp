/*アルゴリズムと工夫点(Belt's Can Badge/CPU: 30 ms Memory: 4292 KB  Length: 994 B)
動的計画法で解く．
下記の DP テーブルを考える．

dp[i][j][k] := 列優先順で i (∈ [0, 2 * W)) 番目の区画まで缶バッジを置くかどうか決めた時，
               i - 1 番目の区画，i - 2 番目の区画それぞれでの缶バッジの置き状況がj, k の時の，
               置いた缶バッジの最大個数

すると解は，max_{j, k ∈ [0, 1]}(dp[2 * W - 1][j][k]) となる．
最悪計算量は，O(2 * W * 2 ^ {2}) < 10 ^ 7 となり，高速．
*/
#include<iostream>
#include<vector>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
#define H 2
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

typedef pair<int, int> P;

int w;

int main(){
    int i;

    scanf("%d", &w);
    vector<string> s(H);
    rep(i, 2)cin >> s[i];

    const int NIL = -1;
    vector<vector<int> > dp(2, vector<int>(2, 0));
    rep(i, 2 * w){
        int y = i % 2, x = i / 2;

        vector<vector<int> > nxt(2, vector<int>(2, NIL));
        int j, k;
        rep(j, 2)rep(k, 2)if(dp[j][k] != NIL){
            if(
                s[y][x] == '.' && 
                ((y == 0 && k == 0) || (y == 1 && j == 0 && k == 0))
            )nxt[1][j] = max(nxt[1][j], dp[j][k] + 1);
            nxt[0][j] = max(nxt[0][j], dp[j][k]);
        }

        swap(dp, nxt);
    }

    printf("%d\n", max(
        max(dp[0][0], dp[0][1]), 
        max(dp[1][0], dp[1][1])
    ));
    return 0;
}