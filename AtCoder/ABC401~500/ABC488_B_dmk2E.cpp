/*アルゴリズムと工夫点(Abstract/CPU: 1 ms Memory: 3604 KB  Length: 468 B)
アルファベット順に，S が含まれるアルファベットを末尾に追加していってできる文字列を出力すればよい．
*/
#include<iostream>
#include<vector>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
#define ALFA 26
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

string s;

int main(){
    int i;

    cin >> s;
    int is_exist = 0;
    for(char c : s)is_exist |= (1 << ((int)c - (int)'a'));

    string t = "";
    rep(i, ALFA)if((is_exist >> i) & 1)t += (char)((int)'a' + i);
    cout << t << endl;
    return 0;
}