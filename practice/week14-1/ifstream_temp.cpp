#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    ifstream is{ "temp.txt" };
    if (!is) {
        cerr << "파일 오픈에 실패하였습니다" << endl;
        exit(1);
    }

    int hour;
    double temperature;

    // 파일에서 정수(hour)와 실수(temperature)를 한 쌍씩 연속해서 읽음
    while (is >> hour >> temperature) {
        cout << hour << "시: 온도 " << temperature << endl;
    }

    return 0;
}