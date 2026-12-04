// 상품을 생성하고 지정된 카드에 구매한 강화를 적용합니다.
// open()의 참조 매개변수로 원본 덱과 소지금을 직접 수정합니다.
#pragma once
#include "Deck.h"
#include "ConsoleUI.h"
class Shop
{
  public:
    void open(Deck &deck, int &money, ConsoleUI &ui, std::mt19937 &rng);
};
