#pragma once
#include <iostream>
#include <string>
using namespace std;

class User {
protected:
    int hp;
    int itemCnt;

public:
    User() : hp(20), itemCnt(0) {}
    virtual ~User() {}

    void DecreaseHP(int dec_hp) {
        hp -= dec_hp;
    }

    void IncreaseHP(int inc_hp) {
        hp += inc_hp;
    }

    void IncreaseItem() {
        itemCnt++;
    }

    int GetHP() const {
        return hp;
    }

    virtual void DoAttack() const {
        cout << "공격합니다!" << endl;
    }

    friend ostream& operator<<(ostream& os, const User& user) {
        os << "현재 HP는 " << user.hp << "이고, 먹은 아이템은 총 " << user.itemCnt << "개 입니다";
        return os;
    }
};

class Magician : public User {
public:
    void DoAttack() const override {
        cout << "마법 사용!" << endl;
    }
};

class Warrior : public User {
public:
    void DoAttack() const override {
        cout << "베기 사용!" << endl;
    }
};