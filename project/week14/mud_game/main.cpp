#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include "user.h"

using namespace std;

const int mapX = 5;
const int mapY = 5;

// map.txt를 읽어 2차원 벡터 맵을 초기화하는 함수 (예외 처리 포함)
vector<vector<int>> loadMap(const string& filename) {
    ifstream file(filename);
    if (!file) {
        throw runtime_error("맵 파일을 열 수 없습니다: " + filename);
    }

    vector<vector<int>> map(mapY, vector<int>(mapX, 0));
    for (int y = 0; y < mapY; y++) {
        for (int x = 0; x < mapX; x++) {
            if (!(file >> map[y][x])) {
                throw runtime_error("맵 파일의 데이터 형식이 잘못되었거나 크기가 부족합니다.");
            }
            if (map[y][x] < 0 || map[y][x] > 4) {
                throw out_of_range("유효하지 않은 맵 타일 값이 포함되어 있습니다.");
            }
        }
    }
    file.close();
    return map;
}

// 지도와 사용자 위치 출력
void displayMap(const vector<vector<int>>& map, int user_x, int user_y) {
    for (int i = 0; i < mapY; i++) {
        for (int j = 0; j < mapX; j++) {
            if (i == user_y && j == user_x) {
                cout << " USER |";
            }
            else {
                int posState = map[i][j];
                switch (posState) {
                case 0:
                    cout << "      |";
                    break;
                case 1:
                    cout << "아이템|";
                    break;
                case 2:
                    cout << "  적  |";
                    break;
                case 3:
                    cout << " 포션 |";
                    break;
                case 4:
                    cout << "목적지|";
                    break;
                }
            }
        }
        cout << endl;
        cout << " -------------------------------- " << endl;
    }
}

// 이동하려는 곳이 유효한 좌표인지 확인 (범위 이탈 시 out_of_range 예외 발생)
void checkXY(int user_x, int mapX, int user_y, int mapY) {
    if (user_x < 0 || user_x >= mapX || user_y < 0 || user_y >= mapY) {
        throw out_of_range("맵을 벗어났습니다. 다시 돌아갑니다.");
    }
}

// 목적지 도착 여부 확인
bool checkGoal(const vector<vector<int>>& map, int user_x, int user_y) {
    return map[user_y][user_x] == 4;
}

// 아이템, 적, 포션 이벤트 처리
void checkState(vector<vector<int>>& map, int user_x, int user_y, User* user) {
    int state = map[user_y][user_x];
    if (state == 1) {
        cout << "아이템이 있습니다!" << endl;
        user->IncreaseItem();
        map[user_y][user_x] = 0;
    }
    else if (state == 2) {
        cout << "적이 있습니다. HP가 2 줄어듭니다." << endl;
        user->DecreaseHP(2);
        user->DoAttack();
    }
    else if (state == 3) {
        cout << "포션이 있습니다. HP가 2 늘어납니다." << endl;
        user->IncreaseHP(2);
        map[user_y][user_x] = 0;
    }
}

// HP가 0 이하인지 확인
bool checkUser(const User* user) {
    return user->GetHP() > 0;
}

int main() {
    User* user = nullptr;

    try {
        // 1. map.txt에서 맵 불러오기
        vector<vector<int>> map = loadMap("map.txt");

        // 2. 직업 선택 (잘못된 선택 시 invalid_argument 예외 처리)
        int jobChoice;
        cout << "직업을 선택하세요 (1: 마법사, 2: 전사): ";
        if (!(cin >> jobChoice) || (jobChoice != 1 && jobChoice != 2)) {
            throw invalid_argument("잘못된 직업 선택입니다. 1 또는 2만 입력해야 합니다.");
        }

        if (jobChoice == 1)
            user = new Magician();
        else
            user = new Warrior();

        int user_x = 0;
        int user_y = 0;

        while (true) {
            cout << "\n명령어를 입력하세요 (상,하,좌,우,지도,정보,종료): ";
            string user_input;
            cin >> user_input;

            if (user_input == "종료") {
                cout << "종료합니다." << endl;
                break;
            }
            else if (user_input == "지도") {
                displayMap(map, user_x, user_y);
                continue;
            }
            else if (user_input == "정보") {
                cout << *user << endl;
                continue;
            }

            int next_x = user_x;
            int next_y = user_y;

            try {
                if (user_input == "상") {
                    next_y -= 1;
                }
                else if (user_input == "하") {
                    next_y += 1;
                }
                else if (user_input == "좌") {
                    next_x -= 1;
                }
                else if (user_input == "우") {
                    next_x += 1;
                }
                else {
                    // 잘못된 명령어 입력 예외
                    throw invalid_argument("잘못된 입력입니다.");
                }

                // 맵 경계 이탈 예외 검사
                checkXY(next_x, mapX, next_y, mapY);

                user_x = next_x;
                user_y = next_y;

                if (user_input == "상") cout << "위로 한 칸 올라갑니다." << endl;
                else if (user_input == "하") cout << "아래로 한 칸 내려갑니다." << endl;
                else if (user_input == "좌") cout << "왼쪽으로 이동합니다." << endl;
                else if (user_input == "우") cout << "오른쪽으로 이동합니다." << endl;

                displayMap(map, user_x, user_y);
                checkState(map, user_x, user_y, user);

                if (!checkUser(user)) {
                    cout << "HP가 0 이하가 되었습니다. 실패했습니다. 게임을 종료합니다." << endl;
                    break;
                }

                if (checkGoal(map, user_x, user_y)) {
                    cout << "목적지에 도착했습니다! 축하합니다! 게임을 종료합니다." << endl;
                    break;
                }
            }
            catch (const out_of_range& e) {
                cout << e.what() << endl;
            }
            catch (const invalid_argument& e) {
                cout << e.what() << endl;
            }
        }
    }
    catch (const exception& e) {
        cerr << "오류 발생: " << e.what() << endl;
        delete user;
        return 1;
    }

    delete user;
    return 0;
}