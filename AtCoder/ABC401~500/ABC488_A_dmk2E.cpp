/*アルゴリズムと工夫点(AB/CPU: 1 ms Memory: 3692 KB  Length: 362 B)
U 1, 2文字目が，S, T それぞれに含まれているか否かで判定できる．
*/
#include<iostream>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

string s, t, u;

int main(){
    cin >> s >> t >> u;
    printf("%s\n", (u[0] == s[0] || u[0] == s[1]) && 
                   (u[1] == t[0] || u[1] == t[1]) ? "Yes" : "No");
    return 0;
}