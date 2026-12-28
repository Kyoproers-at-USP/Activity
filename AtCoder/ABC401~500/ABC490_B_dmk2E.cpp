/*アルゴリズムと工夫点(/CPU:  ms Memory:  KB  Length:  B)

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
    int i;

    scanf("%d", &n);
    vector<int> a(n), b(n);
    rep(i, n)scanf("%d", &a[i]);
    rep(i, n)scanf("%d", &b[i]);

    auto calc = [&](int start_b_id) -> int{
        int i, ans = 0;

        rep(i, n)ans += a[i] == b[(start_b_id + i) % n];
        return ans;
    };
    int ans = 0;
    rep(i, n)ans = max(ans, calc(/* start_b_id = */ i));

    printf("%d\n", ans);
    return 0;
}