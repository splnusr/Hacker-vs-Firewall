#include "WinCompat.h"
#include "Card.h"

Card::Card(int i, int s, int n) : id(i), suit(s), number(n), power(n) {}

bool Card::connects(const Card& other) const
{
    return joker || other.joker || suit == other.suit || number == other.number;
}

int Card::attack() const
{
    return effect == Effect::TripleHit ? power * 3 : power;
}

bool Card::makeJoker()
{
    if (joker) { return false; }
    joker = true;
    effect = Effect::None; // 조커와 x3은 중첩하지 않습니다.
    return true;
}

bool Card::makeTriple()
{
    if (joker || effect == Effect::TripleHit) { return false; }
    effect = Effect::TripleHit;
    return true;
}

std::string Card::label() const
{
    const char* suits[] = {"D", "H", "S", "C"};
    return (joker ? std::string("JOKER") : std::string(suits[suit]) + std::to_string(number)) +
        " ATK:" + std::to_string(attack()) + (effect == Effect::TripleHit ? " [x3]" : "");
}
