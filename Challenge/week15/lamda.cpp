#include <iostream>
using namespace std;

int main()
{
	// TODO 1: 평균을 계산하는 람다식 작성
	auto average = [](int a, int b) { return (a + b) / 2.0; };

	// TODO 2: 합격 여부를 판별하는 람다식 작성
	auto is_pass = [](double avg) { return avg >= 60.0; };

	int mid, final;

	cout << "중간고사와 기말고사 점수 입력: ";
	cin >> mid >> final;

	// TODO 3: 람다식을 호출하여 평균 계산
	double avg = average(mid, final);
	cout << "평균 점수: " << avg << endl;

	// TODO 4: 람다식을 호출하여 합격 여부 출력
	cout << "합격 여부: " << (is_pass(avg) ? "합격" : "불합격") << endl;

	return 0;
}