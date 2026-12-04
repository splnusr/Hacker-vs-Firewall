// 메뉴, 전투, 보상, 상점을 연결하는 게임 진행 담당입니다.
// deck, ui, shop을 보유하며 money는 라운드를 넘어 유지됩니다.
// calculate()는 화면 출력 없이 계산 결과만 반환합니다.
#pragma once
#include "Deck.h"
#include "Firewall.h"
#include "ConsoleUI.h"
#include "Shop.h"
// 최종 피해 = 선택한 카드 합계 × 최종 배율 + 선택하지 않은 카드 공격력.
struct ComboResult
{
    long long sum = 0, multiplier = 1, leftover = 0, settled = 0;
    std::vector<long long> segments; // 선택 순서대로 정산하는 구간별 피해
    std::string receipt() const;
    long long damage() const
    {
        return settled + sum * multiplier + leftover;
    }
};
class GameManager
{
    Deck deck;
    ConsoleUI ui;
    Shop shop;
    std::mt19937 rng;
    int money = 0;
    bool battle(Firewall &wall);
    void chooseCards(const Firewall& wall, std::vector<Card>& hand, std::vector<int>& order);
    ComboResult animateAttack(const Firewall& wall, const std::vector<Card>& hand, const std::vector<int>& order);
    void applyDamage(Firewall& wall, const std::vector<Card>& hand, const std::vector<int>& order, const ComboResult& result);

  public:
    GameManager(unsigned seed, bool animation);
    void run();
    static ComboResult calculate(const std::vector<Card> &hand, const std::vector<int> &order);
};
