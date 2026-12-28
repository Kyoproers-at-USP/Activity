/*アルゴリズムと工夫点(Meeting Room Reservation/CPU: 105 ms Memory: 5312 KB  Length: 827 B)
ソート + 二分探索で解く．
求める解は，N - (t ∈ [s, e) で常に空いて**いない**部屋の数) となる．
(t ∈ [a, b) で常に空いていない部屋の数) = (時刻 e 未満の L_{i} を持つ部屋の数) - (時刻 s 以下の R_{i} を持つ部屋の数)
となる．これは，L, R 毎に，時刻の値を持つ配列上で二分探索を行うことで計算できる．
最悪計算量は，O((N + M) * log2(N)) < 10 ^ 7 となり，高速．
*/
#include<iostream>
#include<vector>
#include<algorithm>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int n, q;

int main(){
    int i;

    scanf("%d%d", &n, &q);
    vector<int> l_t, r_t;
    rep(i, n){
        int l, r;
        scanf("%d%d", &l, &r);

        l_t.push_back(l);
        r_t.push_back(r);
    }

    sort(l_t.begin(), l_t.end());
    sort(r_t.begin(), r_t.end());

    while(q--){
        int s, e;
        scanf("%d%d", &s, &e);

        int sum_l_until_e = lower_bound(l_t.begin(), l_t.end(), e) - l_t.begin();
        int sum_r_until_s = upper_bound(r_t.begin(), r_t.end(), s) - r_t.begin();

        printf("%d\n", n - (sum_l_until_e - sum_r_until_s));
    }
    return 0;
}