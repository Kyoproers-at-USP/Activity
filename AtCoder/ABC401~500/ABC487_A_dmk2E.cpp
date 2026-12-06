/*アルゴリズムと工夫点(Inch/CPU: 1 ms Memory: 3860 KB  Length: 308 B)
cm の単位に直して比較すればよい．
*/
#include<iostream>
#include<cassert>
#define rep(i, n) for(i = 0;i < (int)(n);i++)
#define INCH_CM 2.54
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

int a, b;

int main(){
    scanf("%d%d", &a, &b);
    printf("%s\n", INCH_CM * a < b ? "B" : "A");
    return 0;
}