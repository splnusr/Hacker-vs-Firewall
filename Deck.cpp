#include "WinCompat.h"
// 원본 카드와 뽑을 카드·버린 카드의 위치를 관리합니다.
#include "Deck.h"
#include "GameRules.h"
#include <algorithm> // 검색, 섞기, 최솟값·최댓값 등 표준 알고리즘
#include <numeric> // 연속된 카드 ID를 채우는 iota
// 일반 카드 32장과 기본 조커 1장으로 시작 덱 33장을 만듭니다.
Deck::Deck(unsigned seed) : rng(seed)
{
    for (int s = 0; s < 4; ++s)
    {
        for (int n = 1; n <= GameRules::MaxNumber; ++n)
        {
            cards.emplace_back(s * GameRules::MaxNumber + n - 1, s, n);
        }
    }
    cards.emplace_back(32, 0, 1);
    cards.back().makeJoker();
    resetRound();
}

// 강화 정보는 유지하고, 카드 ID 전체를 다시 섞어 라운드를 준비합니다.
void Deck::resetRound()
{
    discarded.clear();
    drawPile.resize(cards.size());
    std::iota(drawPile.begin(), drawPile.end(), 0);
    std::shuffle(drawPile.begin(), drawPile.end(), rng);
}

// 손패 7장을 뽑습니다. 덱이 비면 버린 카드만 다시 섞습니다.
std::vector<int> Deck::drawHand()
{
    std::vector<int> hand;
    std::vector<int> deferred; // 이번 손패에 못 넣은 조커는 따로 보관합니다.
    hand.reserve(GameRules::HandSize);
    deferred.reserve(GameRules::MaxJokers);
    int jokersDrawn = 0;

    while (hand.size() < static_cast<size_t>(GameRules::HandSize)) {
        if (drawPile.empty()) {
            drawPile.swap(discarded);
            std::shuffle(drawPile.begin(), drawPile.end(), rng);
        }
        if (drawPile.empty()) { break; }

        int id = drawPile.back();
        drawPile.pop_back();
        if (cards[id].joker && jokersDrawn >= GameRules::MaxJokersPerHand) {
            deferred.push_back(id);
            continue;
        }
        hand.push_back(id);
        if (cards[id].joker) { ++jokersDrawn; }
    }

    // 조커를 삭제하거나 버리지 않고 다음 턴에 다시 뽑을 수 있게 돌려놓습니다.
    drawPile.insert(drawPile.end(), deferred.begin(), deferred.end());
    return hand;
}

// 이번 손패의 ID를 버린 카드 목록 끝에 추가합니다.
void Deck::discard(const std::vector<int> &hand)
{
    discarded.insert(discarded.end(), hand.begin(), hand.end());
}

int Deck::jokerCount() const
{
    return static_cast<int>(std::count_if(cards.begin(), cards.end(),
        [](const Card& card) { return card.joker; }));
}

bool Deck::convertToJoker(int id)
{
    if (id < 0 || id >= static_cast<int>(cards.size()) || jokerCount() >= GameRules::MaxJokers) {
        return false;
    }
    return cards[id].makeJoker();
}
