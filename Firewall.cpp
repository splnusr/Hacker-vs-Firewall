#include "WinCompat.h"
// 라운드 목표의 체력과 남은 턴을 관리합니다.
#include "Firewall.h"
#include <algorithm> // 검색, 섞기, 최솟값·최댓값 등 표준 알고리즘
// 라운드 이름, 최대 체력, 제한 턴을 설정합니다.
Firewall::Firewall(std::string n, long long h, int t) : name(n), hp(h), maxHp(h), turns(t)
{
}

// 피해를 적용하되 체력이 음수가 되지 않게 합니다.
void Firewall::hit(long long damage)
{
    hp = std::max(0LL, hp - damage);
}

// 체력이 0이면 돌파 성공입니다.
bool Firewall::cleared() const
{
    return hp == 0;
}

// 마지막 턴에 돌파한 경우는 성공으로 처리하고, 미돌파 상태만 검거합니다.
bool Firewall::caught() const
{
    return !cleared() && turns <= 0;
}
