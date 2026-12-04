#pragma once
// 게임에서 공통으로 사용하는 규칙입니다.
namespace GameRules {
    constexpr int HandSize = 7;
    constexpr int MinNumber = 1;
    constexpr int MaxNumber = 8;
    constexpr int MaxJokersPerHand = 1;
    constexpr int IdleFrameMs = 100; // 카드 선택 중 초당 10회 화면 갱신
    constexpr int MaxJokers = 3; // 시작 1장 + 상점 개조 최대 2장
    constexpr int JokerPrice = 22;
    constexpr int TriplePrice = 14;
    constexpr int RoundCount = 4;
    constexpr long long RoundHealth[RoundCount] = {300, 525, 813, 1250};
}
