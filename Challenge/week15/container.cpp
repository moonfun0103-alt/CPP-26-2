#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <set>
#include <map>
using namespace std;

int main()
{
	vector<string> students = {
		"Kim", "Lee", "Park", "Kim", "Choi", "Lee"
	};

	queue<string> q;
	stack<string> st;
	set<string> s;
	map<string, int> m;

	// TODO 1: 각 컨테이너에 데이터 저장
	for (const string& name : students) {
		q.push(name);
		st.push(name);
		s.insert(name);
		m[name]++;
	}

	// TODO 2: 각 컨테이너의 데이터를 출력
	cout << "[vector] 전체 신청 기록" << endl;
	for (const string& name : students) {
		cout << name << " ";
	}
	cout << "\n\n";

	cout << "[queue] 신청 순서대로 처리" << endl;
	while (!q.empty()) {
		cout << q.front() << " ";
		q.pop();
	}
	cout << "\n\n";

	cout << "[stack] 최근 신청부터 처리" << endl;
	while (!st.empty()) {
		cout << st.top() << " ";
		st.pop();
	}
	cout << "\n\n";

	cout << "[set] 중복을 제외한 학생 명단" << endl;
	for (const string& name : s) {
		cout << name << " ";
	}
	cout << "\n\n";

	cout << "[map] 학생별 신청 횟수" << endl;
	for (const auto& pair : m) {
		cout << pair.first << " : " << pair.second << endl;
	}

	return 0;
}