// 터미널 입력과 문자 화면, 색상 및 이동 연출을 담당합니다.
// animated가 true일 때 커서 제어와 색상, 지연 연출을 사용합니다.
// key()는 방향키를 Left/Right/Up/Down으로, Space와 Enter를 Confirm으로 통일합니다.
#pragma once
#include <string> // 문자열 저장과 조합
#include "Card.h"
#include "Firewall.h"
#include <vector> // 여러 카드와 선택 순서를 저장하는 가변 배열
class ConsoleUI
{
    bool animated;
    mutable bool fastForward = false;
    bool skipRequested() const;

  public:
    explicit ConsoleUI(bool animation = true);
    ~ConsoleUI();
    int shopMenu(int money,const std::vector<Card>& cards,const std::vector<std::string>& labels,const std::vector<int>& prices,const std::vector<bool>& sold) const;
    void scene(const std::string& title, int kind=0) const;
    enum
    {
        Left = 1000,
        Right,
        Up,
        Down,
        Confirm,
        Other,
        Tick // 입력 없는 화면 갱신 시점
    };
    int key(int timeoutMs = -1) const;
    void waitAny() const;
    int menu(const std::string &title, const std::vector<std::string> &options,
             const std::string &detail = "") const;
    void table(const Firewall &wall, int money, const std::vector<Card> &hand,
               const std::vector<int> &order, long long sum, long long mult, long long extra,
               int active = -1, int lift = 0, const std::string &message = "BUILD YOUR CHAIN",
               int focus = -1, bool finalView = false, long long shownDamage = -1, int resolutionPhase = 3, int animationTick = 0) const;
    void finalDamage(const Firewall& wall,int money,const std::vector<Card>& hand,const std::vector<int>& order,long long sum,long long mult,long long extra,const std::string& receipt="",long long unused=-1) const;
    void pause(int ms = 250) const;
    void beginAnimation() const { fastForward = false; }
};
