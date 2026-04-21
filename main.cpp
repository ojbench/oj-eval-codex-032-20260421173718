#include "src.hpp"
#include <iostream>
using namespace std;
int main(){
    pylist ls; ls.append(1); cout << (pylist)ls[0] << "\n"; // expect [1]
    ls.append(2); cout << (pylist)ls[1] << "\n"; // [2]
    auto p = ls.pop(); cout << p << "\n"; // [2]
    ls.append(3); cout << (pylist)ls[1] << "\n"; // [3]
    pylist ls2 = ls; ls.append(4); cout << (pylist)ls2[2] << "\n"; // [4]
    pylist ls3; ls3.append(6); ls[0] = ls3; cout << (pylist)ls2[0][0] << "\n"; // [6]
    ls2.append(ls3); ls2[3].append(7); ls[1] = pylist(); cout << (pylist)ls[0][1] << "\n"; // [7]
    ls2[2] = ls[1]; ls2[1].append(8); cout << (pylist)ls2[2][0] << "\n"; // [8]
    cout << ls << "\n"; cout << ls2 << "\n"; cout << ls3 << "\n";
    return 0;
}
