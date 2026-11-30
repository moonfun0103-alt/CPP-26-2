#include <iostream>
using namespace std;

int main()
{
    int pizza_slices = 0;
    int persons = -1;
    int slices_per_person = 0;

    try
    {
        cout << "피자 조각수를 입력하시오: ";
        cin >> pizza_slices;
        cout << "사람수를 입력하시오: ";
        cin >> persons;

        // 0으로 나누는 예외 상황 감지 시 예외 발생(throw)
        if (persons == 0)
            throw persons;

        // 예외가 발생하면 아래 두 줄은 실행되지 않고 건너뜀
        slices_per_person = pizza_slices / persons;
        cout << "한사람당 피자는 " << slices_per_person << "입니다." << endl;
    }
    catch (int e) // throw로 던져진 int형 값을 매개변수 e로 받음
    {
        cout << "사람이 " << e << " 명 입니다. " << endl;
    }

    return 0;
}