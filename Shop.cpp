#include "WinCompat.h"
#include "Shop.h"
#include "GameRules.h"
#include <algorithm>

// 원본 덱에서 구매 가능한 카드만 골라, 대상이 고정된 세 상품을 만듭니다.
void Shop::open(Deck& deck, int& money, ConsoleUI& ui, std::mt19937& rng)
{
    struct Offer { int target; bool joker; int price; bool sold = false; };
    std::vector<int> targets;
    for (int i = 0; i < static_cast<int>(deck.cards.size()); ++i) {
        if (!deck.cards[i].joker && deck.cards[i].effect == Effect::None) { targets.push_back(i); }
    }
    std::shuffle(targets.begin(), targets.end(), rng);
    std::vector<Offer> offers;
    int jokerOffers = 0;
    int remaining = GameRules::MaxJokers - deck.jokerCount();
    for (int id : targets) {
        if (offers.size() == 3) { break; }
        bool transform = jokerOffers < remaining && (offers.empty() || rng() % 2 == 0);
        if (deck.cards[id].effect == Effect::TripleHit) { transform = jokerOffers < remaining; }
        if (!transform && deck.cards[id].effect == Effect::TripleHit) { continue; }
        offers.push_back({id, transform, transform ? GameRules::JokerPrice : GameRules::TriplePrice});
        if (transform) { ++jokerOffers; }
    }
    for (;;) {
        std::vector<Card> cards;
        std::vector<std::string> labels;
        std::vector<int> prices;
        std::vector<bool> sold;
        for (const Offer& offer : offers) {
            cards.push_back(deck.cards[offer.target]);
            labels.push_back(offer.joker ? "BECOME JOKER" : "POWER x3");
            prices.push_back(offer.price);
            sold.push_back(offer.sold);
        }
        // 보통 세 상품입니다. 구매 가능한 카드가 부족하면 다음 라운드로 진행합니다.
        if (offers.size() < 3) { ui.menu("SHOP COMPLETE", {"NEXT FIREWALL"}); return; }
        int choice = ui.shopMenu(money, cards, labels, prices, sold);
        if (choice == 3) { return; }
        Offer& offer = offers[choice];
        if (offer.sold || money < offer.price) {
            ui.menu("UNAVAILABLE", {"BACK"}, "Sold out or insufficient credits.");
            continue;
        }
        Card preview = deck.cards[offer.target];
        if (offer.joker) { preview.makeJoker(); } else { preview.makeTriple(); }
        std::string details = deck.cards[offer.target].label() + " -> " + preview.label();
        if (offer.joker) { details += " / ANY LINK, NO MULTIPLIER BONUS / x3 REMOVED"; }
        if (ui.menu("CONFIRM UPGRADE", {"BUY / $" + std::to_string(offer.price), "CANCEL"}, details) != 0) { continue; }
        bool applied = offer.joker ? deck.convertToJoker(offer.target) : deck.cards[offer.target].makeTriple();
        if (applied) { money -= offer.price; offer.sold = true; }
    }
}
