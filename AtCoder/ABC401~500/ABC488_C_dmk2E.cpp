/*アルゴリズムと工夫点(Swap to Gather 2/CPU: 8 ms Memory: 6288 KB  Length: 743 B)
累積和を用いて解く．
S に含まれる '1' の数を sum_one とする．
'1' を集合させる，長さ sum_one の区間を固定し，その時の'1'を集合させるための最小回数を数えていけばよい．
この回数は，sum_one - (その区間に含まれる'1' の個数) となる．
最悪計算量は，O(N) < 10 ^ 7 となり，高速．
*/
#include<iostream>
#include<vector>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int n;
string s;

int main(){
    int i;

    scanf("%d", &n);
    cin >> s;

    vector<int> sum_1(n + 1);
    sum_1[0] = 0;
    rep(i, n)sum_1[i + 1] = sum_1[i] + (s[i] == '1');
    auto getSum = [&](int begin, int end) -> int{
        return sum_1[end] - sum_1[begin];
    };

    int ans = 2 * n;
    for(i = 0;i + sum_1[n] <= n;i++)
        ans = min(
            ans, 
            sum_1[n] - getSum(
                /* begin = */ i, 
                /* end = */ i + sum_1[n]
        ));
    printf("%d\n", ans);
    return 0;
}