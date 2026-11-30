#include <iostream>
#include <fstream> // 파일 스트림을 사용하기 위한 헤더
using namespace std;

int main()
{
    // 파일의 입력 스트림 생성 및 초기화 ("numbers.txt" 파일 열기)
    ifstream is{ "numbers.txt" };

    // 파일이 정상적으로 열렸는지 확인
    if (!is) {
        cerr << "파일 오픈에 실패하였습니다" << endl;
        exit(1);
    }

    int number;
    // 파일 끝(EOF)에 도달할 때까지 공백 단위로 정수를 읽어 변수에 저장
    while (is >> number) {
        cout << number << " ";
    }

    cout << endl;
    return 0;
}