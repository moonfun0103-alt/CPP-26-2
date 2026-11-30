#include <iostream>
#include <fstream> // 파일 스트림을 사용하기 위한 헤더
using namespace std;

int main()
{
    // 파일의 출력 스트림 생성 및 초기화 ("numbers.txt" 파일 생성/열기)
    ofstream os{ "numbers.txt" };

    // 파일이 정상적으로 열렸는지 확인
    if (!os) {
        cerr << "파일 오픈에 실패하였습니다" << endl;
        exit(1);
    }

    // 0부터 99까지 공백을 두고 파일에 데이터 출력
    for (int i = 0; i < 100; i++)
        os << i << " ";

    return 0;
}