// 라운드 목표의 체력과 남은 턴을 관리합니다.
// hp는 현재 체력, maxHp는 최대 체력, turns는 남은 공격 기회입니다.
#pragma once
#include <string> // 문자열 저장과 조합
class Firewall
{
  public:
    std::string name;
    long long hp, maxHp;
    int turns;
    Firewall(std::string name, long long health, int limit);
    void hit(long long damage);
    bool cleared() const;
    bool caught() const;
};
