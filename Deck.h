// 원본 카드와 뽑을 카드·버린 카드의 위치를 관리합니다.
// cards에는 실제 카드가 있고 drawPile과 discarded에는 카드 ID만 저장합니다.
// rng는 섞기에 사용하는 난수 생성기입니다. 같은 seed면 같은 순서를 재현합니다.
#pragma once
#include "Card.h"
#include <vector> // 여러 카드와 선택 순서를 저장하는 가변 배열
#include <random> // 난수 생성기와 무작위 시작값
class Deck
{
    std::vector<int> drawPile, discarded;
    std::mt19937 rng;

  public:
    std::vector<Card> cards;
    explicit Deck(unsigned seed);
    int jokerCount() const;
    bool convertToJoker(int id);
    void resetRound();
    std::vector<int> drawHand();
    void discard(const std::vector<int> &hand);
};
