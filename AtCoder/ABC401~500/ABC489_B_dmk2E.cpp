/*アルゴリズムと工夫点(Matchups/CPU: 2 ms Memory: 3800 KB  Length: 545 B)
被りが無いように，(A, B) の組の数を数え上げればよい．
A < B とした時の A の値に対する B の被りのない集合を管理すると楽．
*/
#include<iostream>
#include<vector>
#include<set>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int n, m;

int main(){
    int i;

    scanf("%d%d", &n, &m);
    vector<set<int> > st(n);
    while(m--){
        int a, b;
        scanf("%d%d", &a, &b);
        a--;b--;

        if(a > b)swap(a, b);
        st[a].insert(b);
    }

    int ans = 0;
    rep(i, n)ans += st[i].size();
    printf("%d\n", ans);
    return 0;
}