#include <iostream>
#include <fstream>
#include <vector> // 동적 배열 vector를 사용하기 위한 헤더
using namespace std;

// 시간과 온도 데이터를 하나로 묶어 관리하기 위한 클래스
class TempData {
public:
    int hour;
    double temperature;
};

int main()
{
    ifstream is{ "temp.txt" };
    if (!is) {
        cerr << "파일 오픈에 실패하였습니다" << endl;
        exit(1);
    }

    vector<TempData> temps; // TempData 객체들을 저장할 벡터 선언
    int hour;
    double temperature;

    // 파일에서 읽은 값을 TempData 객체로 만들어 벡터 끝에 추가
    while (is >> hour >> temperature) {
        temps.push_back(TempData{ hour, temperature });
    }

    // 범위 기반 for문(Range-based for loop)으로 벡터의 모든 요소 출력
    for (TempData t : temps) {
        cout << t.hour << "시: 온도 " << t.temperature << endl;
    }

    return 0;
}