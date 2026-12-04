// 카드 한 장의 정보와 연결 조건을 관리합니다.
// id는 덱 안의 고유 번호, suit는 무늬(0~3), number는 연결용 숫자입니다.
// power는 강화할 수 있는 공격력이며 number와 별도로 유지합니다.
// effect는 추가 효과이며 특수 효과 구매 시 교체됩니다.
#pragma once
#include <string> // 문자열 저장과 조합
enum class Effect
{
    None,
    TripleHit
};
class Card
{
  public:
    int id, suit, number, power;
    bool joker = false;
    bool makeJoker();
    bool makeTriple();
    Effect effect = Effect::None;
    Card(int id, int suit, int number);
    bool connects(const Card &other) const;
    std::string label() const;
    int attack() const;
};
