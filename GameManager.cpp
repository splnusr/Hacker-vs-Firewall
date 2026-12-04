#include "WinCompat.h"
// 메뉴, 전투, 보상, 상점을 연결하는 게임 진행 담당입니다.
#include "GameManager.h"
#include "GameRules.h"
#include <stdexcept> // 잘못된 입력이나 계산 상태를 알리는 예외
#include <algorithm> // 검색, 섞기, 최솟값·최댓값 등 표준 알고리즘
// 덱과 상점 난수의 시작값 및 연출 사용 여부를 설정합니다.
GameManager::GameManager(unsigned seed, bool a) : deck(seed), ui(a), rng(seed)
{
}

// 선택 순서대로 배율을 갱신한 뒤 합계에 최종 배율을 적용합니다.
// 선택 인덱스를 순서대로 검사하고 공격 합계, 배율, 남은 피해를 반환합니다.
ComboResult GameManager::calculate(const std::vector<Card> &hand, const std::vector<int> &order)
{
    // used는 같은 손패 인덱스가 두 번 들어오는 것을 방지합니다.
    ComboResult r;
    std::vector<bool> used(hand.size(), false);
    int previous = -1;
    for (int i : order)
    {
        if (i < 0 || i >= static_cast<int>(hand.size()) || used[i])
        {
            throw std::invalid_argument("잘못된 카드 선택");
        }
        used[i] = true;
        // 첫 카드는 자유롭게 내고, 두 번째부터 연결과 배율을 검사합니다.
        if (previous >= 0)
        {
            const Card &a = hand[previous];
            const Card &b = hand[i];
            if (!a.connects(b))
            {
                r.segments.push_back(r.sum * r.multiplier);
                r.settled += r.sum * r.multiplier;
                r.sum = 0;
                r.multiplier = 1;
            }
            else if (a.joker || b.joker) { /* 조커 연결에서는 현재 배율 유지 */ }
            else if (a.suit == b.suit)
            {
                ++r.multiplier;
            }
            else
            {
                r.multiplier *= 2;
            }
        }
        r.sum += hand[i].attack();
        previous = i;
    }
    for (int i = 0; i < static_cast<int>(hand.size()); ++i)
    {
        if (!used[i])
        {
            r.leftover += hand[i].attack();
        }
    }
    if (previous >= 0) { r.segments.push_back(r.sum * r.multiplier); }
    return r;
}

std::string ComboResult::receipt() const
{
    std::string text = "SEGMENTS: ";
    for (size_t i = 0; i < segments.size(); ++i) {
        if (i) { text += " + "; }
        text += std::to_string(segments[i]);
    }
    if (segments.empty()) { text += "0"; }
    return text + " | UNUSED +" + std::to_string(leftover);
}

// 카드 순서를 자유롭게 구성하고 실행 버튼으로 확정합니다.
void GameManager::chooseCards(const Firewall& wall, std::vector<Card>& hand,
                              std::vector<int>& order)
{
    const int execute = static_cast<int>(hand.size());
    const int itemCount = execute + 1;
    int focus = 0;
    std::string message = "BUILD YOUR CHAIN";
    ComboResult result = calculate(hand, order);
    bool selectionChanged = false;
    for (;;) {
        if (selectionChanged) {
            result = calculate(hand, order);
            selectionChanged = false;
        }
        ui.table(wall, money, hand, order, result.sum, result.multiplier,
                 result.leftover + result.settled, -1, 0, message, focus);
        int key = ui.key(GameRules::IdleFrameMs);
        if (key == ConsoleUI::Tick) { continue; }
        if (key == ConsoleUI::Left) { focus = (focus + itemCount - 1) % itemCount; continue; }
        if (key == ConsoleUI::Right) { focus = (focus + 1) % itemCount; continue; }
        if (key == ConsoleUI::Down) { focus = execute; continue; }
        if (key == ConsoleUI::Up) { focus = 0; continue; }
        if (key != ConsoleUI::Confirm) { continue; }
        if (focus == execute) { return; }
        selectionChanged = true;
        auto selected = std::find(order.begin(), order.end(), focus);
        if (selected != order.end()) {
            order.erase(selected);
            message = "SELECTION REMOVED";
        } else {
            order.push_back(focus);
            message = "CARD PLACED / CHECK YOUR LINKS";
            if (order.size() == hand.size()) {
                focus = execute;
                message = "READY / RUN PAYLOAD OR RETURN TO CARDS";
            }
        }
    }
}

// 카드 실행에서만 합산·배율 연출을 하고, 마지막에 처음부터 반복하지 않습니다.
ComboResult GameManager::animateAttack(const Firewall& wall, const std::vector<Card>& hand,
                                      const std::vector<int>& order)
{
    ui.beginAnimation();
    std::vector<int> prefix;
    for (int index : order) {
        ComboResult before = calculate(hand, prefix);
        prefix.push_back(index);
        ComboResult after = calculate(hand, prefix);
        const int heights[] = {0, 1, 2, 2, 1, 0};
        for (int tick = 0; tick < 6; ++tick) {
            const ComboResult& step = tick < 3 ? before : after;
            ui.table(wall, money, hand, order, step.sum, step.multiplier, step.settled,
                index, heights[tick], tick < 3 ? "[ INJECT ] OPERAND READY" : "[ MERGE ] VALUE APPLIED",
                -1, false, -1, 3, tick);
            ui.pause(125);
        }
    }
    return calculate(hand, order);
}

void GameManager::applyDamage(Firewall& wall, const std::vector<Card>& hand,
                              const std::vector<int>& order, const ComboResult& result)
{
    // 실제 체력은 한 번만 갱신하고, 연출에는 표시용 복사본을 사용합니다.
    long long oldHp = wall.hp;
    wall.hit(result.damage());
    const int frames = 12;
    for (int frame = 1; frame <= frames; ++frame) {
        Firewall display = wall;
        display.hp = oldHp - (oldHp - wall.hp) * frame / frames;
        ui.table(display, money, hand, order, result.sum, result.multiplier,
            result.leftover + result.settled, -1, 0, "PAYLOAD APPLIED / " + result.receipt(),
            -1, true, result.damage());
        ui.pause(35);
    }
}

bool GameManager::battle(Firewall& wall)
{
    ui.scene("CONNECTING TO FIREWALL", 1);
    deck.resetRound();
    while (!wall.cleared() && !wall.caught()) {
        std::vector<int> ids = deck.drawHand();
        std::vector<Card> hand;
        hand.reserve(ids.size());
        for (int id : ids) { hand.push_back(deck.cards[id]); }
        std::vector<int> order;
        chooseCards(wall, hand, order);
        ComboResult result = animateAttack(wall, hand, order);
        // 구간 계산을 반복하지 않고, 미사용 카드의 기본 피해만 마지막에 더합니다.
        ui.finalDamage(wall, money, hand, order, result.sum, result.multiplier,
                       result.leftover + result.settled, result.receipt(), result.leftover);
        applyDamage(wall, hand, order, result);
        --wall.turns;
        deck.discard(ids);
        ui.table(wall, money, hand, order, result.sum, result.multiplier,
            result.leftover + result.settled, -1, 0,
            std::string(wall.cleared() ? "BREACH COMPLETE" : wall.caught() ? "CAPTURED" : "TURN COMPLETE") +
            " / PRESS ANY KEY / " + result.receipt(), -1, true, result.damage());
        ui.waitAny();
    }
    if (wall.cleared()) {
        ui.scene("FIREWALL SHATTERED", 3);
        money += 10 + wall.turns * 3;
        return true;
    }
    ui.scene("TRACE COMPLETE / CAPTURED", 4);
    return false;
}

// 시작 메뉴에서 출발하여 네 라운드와 중간 상점을 진행합니다.
void GameManager::run()
{
    ui.scene("HACKER vs FIREWALL", 0);
    if (ui.menu("MAIN MENU", {"START RUN", "EXIT"},
                "SUIT +1 / NUMBER x2 / JOKER: ANY LINK, MULTIPLIER HELD") == 1)
    {
        return;
    }
    const char *names[] = {"OUTER GATE", "INNER FIREWALL", "CORE GATE", "ROOT / FINAL SECTOR"};
    for (int round = 0; round < GameRules::RoundCount; ++round)
    {
        Firewall wall(names[round], GameRules::RoundHealth[round], 6);
        if (!battle(wall))
        {
            ui.menu("RUN ENDED", {"RETURN / EXIT"}, "Firewall remained intact. You were captured.");
            return;
        }
        if (round < GameRules::RoundCount - 1)
        {
            shop.open(deck, money, ui, rng);
        }
    }
    ui.scene("ALL SECTORS BREACHED", 5);
    ui.menu("MISSION COMPLETE", {"EXIT"},
            "All firewalls breached. Credits: " + std::to_string(money));
}

