/*アルゴリズムと工夫点(D/vided by 2/CPU: 1 ms Memory: 3820 KB  Length: 456 B)
式変形とシミュレーションにより解く．
問題文より，Σ_{i ∈ [1, K]} A * (1/2)^{i - 1} >= B を満たす，K の最小値を求めればよい．
K → ∞ の時，Σ_{i ∈ [1, K]} A * (1/2)^{i - 1} = 2 * A より，
B >= 2 * A となる場合は総和を B 以上にすることは不可能となる．

また式変形すると，(2 * A - B) * 2 ^ {K - 1} >= A - ① となる．
従って，K = 1 の場合から順に条件式①を満たすかどうか判定していけばよい．
最悪計算量は，O(log2(A)) < 10 ^ 2 となり，十分高速．
*/
#include<iostream>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int a, b;

int main(){
    scanf("%d%d", &a, &b);
    if(b >= 2 * a){
        puts("-1");
        return 0;
    }

    int pow_2 = 1, ans = 1;
    while(2 * a - b < (a + pow_2 - 1) / pow_2){
        pow_2 *= 2;
        ans++;
    }

    printf("%d\n", ans);
    return 0;
}