#include "WinCompat.h"
#include "AsciiStage.h"
#include "GameRules.h"
// 터미널 입력과 문자 화면, 색상 및 이동 연출을 담당합니다.
#include "ConsoleUI.h"
#include <iostream> // 터미널 표준 입출력
#include <algorithm> // 검색, 섞기, 최솟값·최댓값 등 표준 알고리즘
#include <thread> // 연출 중 잠시 기다리는 기능
#include <chrono> // 대기 시간을 밀리초로 표현
#include <windows.h> // Windows 터미널 설정과 화면 크기 조회
#include <conio.h> // Windows에서 키 하나를 즉시 읽는 _getch
#include <io.h>
// Windows에서는 UTF-8과 터미널 제어 기능을 설정합니다.
ConsoleUI::ConsoleUI(bool a) : animated(a)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    DWORD mode = 0;
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleMode(out, &mode))
    {
        animated = a && SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
    else
    {
        animated = false;
    }
    if(animated)std::cout << "\033[?1049h\033[2J\033[?25l" << std::flush;
}

// 터미널 제어 문자로 화면을 지우고 커서를 처음으로 옮깁니다.
ConsoleUI::~ConsoleUI() {
    if(animated)std::cout << "\033[0m\033[?25h\033[?1049l" << std::flush;
}

// 연출을 사용할 때만 지정한 밀리초만큼 기다립니다.
// 키 대기 화면은 건너뛰지 않고, 재생 중인 연출만 빠르게 처리합니다.
bool ConsoleUI::skipRequested() const
{
    if (!_kbhit()) { return false; }
    return key() == Confirm;
}

void ConsoleUI::pause(int ms) const
{
    if (!animated || fastForward) { return; }
    for (int elapsed = 0; elapsed < ms; elapsed += 10) {
        if (skipRequested()) { fastForward = true; return; }
        std::this_thread::sleep_for(std::chrono::milliseconds((std::min)(10, ms-elapsed)));
    }
}

// 방향키와 확인 키를 읽어 메뉴와 카드 선택에 공통으로 사용합니다.
// Windows 확장 키를 방향키 상수로 바꿉니다.
int ConsoleUI::key(int timeoutMs) const
{
    int c = 0;
    if (timeoutMs >= 0) {
        int waited = 0;
        while (!_kbhit() && waited < timeoutMs) {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            waited += 5;
        }
        if (!_kbhit()) { return Tick; }
    }
    c = _getch();
    if (c == 0 || c == 224)
    {
        int k = _getch();
        return k == 75 ? Left : k == 77 ? Right : k == 72 ? Up : k == 80 ? Down : Other;
    }
    return c == ' ' || c == '\r' || c == '\n' ? Confirm : c;
}

// 연출 중 쌓인 입력을 비우고 새 키 입력을 기다립니다.
void ConsoleUI::waitAny() const
{
    if (_isatty(_fileno(stdin)))
    {
        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
    }
    key();
}

// 방향키로 메뉴를 순환하고 확인 시 선택한 항목의 인덱스를 반환합니다.

// kind: 0 부팅, 1 접속, 3 돌파, 4 검거, 5 완료. 공격은 메인 화면에서 처리합니다.
void ConsoleUI::scene(const std::string& title,int kind) const {
    beginAnimation();
    if(kind==0) {
        int frames=animated?84:1;
        for(int frame=0;frame<frames;++frame) {
            AsciiStage a;a.background(frame);a.code(frame,3,a.h-7,45);
            int firewallY=(std::max)(3,(a.h-21)/2);
            a.banner(firewallY,"FIREWALL",frame<25?159:239,frame>=25&&frame<62?frame:0,true);
            if(frame>=25||!animated) {
                int y=a.h/2;
                a.box(a.w/2-43,y-2,86,12,frame<62?197:45);
                a.banner(y,"HACKER",45,frame<62?frame:0);
                a.center(y+8,frame<62?"[ AUTHENTICATION OVERRIDE ... ]":"[ ACCESS GRANTED // IDENTITY REWRITTEN ]",frame<62?197:45);
            }
            a.center(a.h-3,frame<25?"SECURITY SYSTEM ONLINE":"HACKER vs FIREWALL / CONNECTION HIJACKED",159);
            a.present(animated);pause(frame<62?42:55);
        }
        pause(900);
        return;
    }
    if(kind==5) {
        int frames=animated?65:1;
        for(int f=0;f<frames;++f) {
            AsciiStage a;a.background(f);a.code(f,3,a.h-7,45);
            int y=(std::max)(4,a.h/2-7);
            a.box(3,y-3,a.w-6,19,45);
            a.banner(y,"ACCESS",45,f<30?f+1:0);
            a.banner(y+9,"GRANTED",159,f<30?f+1:0);
            a.center(a.h-5,"[ ROOT ACCESS CONFIRMED // ALL FIREWALLS DISABLED ]",45);
            a.center(a.h-3,"[ MISSION COMPLETE // DATA CHANNEL UNLOCKED ]",159);
            a.present(animated);pause(40);
        }
        AsciiStage a;a.background();
        int y=(std::max)(4,a.h/2-7);
        a.banner(y,"ACCESS",45);a.banner(y+9,"GRANTED",159);
        a.center(a.h-5,"[ HACK SUCCESS // ROOT ACCESS CONFIRMED ]",45);
        a.center(a.h-3,"PRESS ANY KEY TO CONTINUE",226);a.present(animated);waitAny();return;
    }
    int frames=animated?36:1;
    for(int f=0;f<frames;++f) {
        AsciiStage a;a.background(f);a.fortress(f,kind==4?2:0,kind==3||kind==5);
        if(kind==1||kind==3||kind==5) {
            a.code(f,3,(std::max)(4,a.h/3-5),kind==3?226:45);
            a.code(f+11,a.h*3/4,(std::max)(2,a.h/4-5),45);
        }
        int cy=a.h/2;
        a.center(cy-1,title,kind==4?197:159);
        a.center(cy+2,kind==4?"[ SIGNAL LOST // TRACE COMPLETE ]":"[ ESTABLISHING UPLINK // ENCRYPTION BYPASS ]",45);
        if(kind==3||kind==5)a.center(cy+10,"[ ROOT ACCESS GRANTED // FIREWALL PROCESS TERMINATED ]",45);
        a.meter(a.h-5,f+1,frames,(std::min)(70,a.w-12));
        a.center(a.h-3,"FIREWALL / NO EXTERNAL GRAPHICS / LIVE ASCII ENGINE",240);
        a.present(animated);pause(35);
    }

}
int ConsoleUI::menu(const std::string& title,const std::vector<std::string>& options,const std::string& detail)const {
    int focus=0;
    for(;;) {
        AsciiStage a;a.background();a.fortress(0,0,false);
        int start=(std::max)(18,a.h/2);
        a.center(start-2,"HACKER vs FIREWALL / "+title,159);
        // 긴 상품 설명은 화면 너비에 맞춰 줄을 나눕니다.
        int width=a.w-10,row=start;
        for(size_t pos=0;pos<detail.size();pos+=width)a.center(row++,detail.substr(pos,width),245);
        ++row;
        for(int i=0;i<static_cast<int>(options.size());++i) {
            a.center(row++,i==focus?">>> [ "+options[i]+" ] <<<":"    "+options[i]+"    ",i==focus?226:245);
            ++row;
        }
        a.center(a.h-2,"ARROWS: MOVE     SPACE / ENTER: CONFIRM",159);a.present(animated);
        int k=key();
        if(k==Left||k==Up)focus=(focus+static_cast<int>(options.size())-1)%options.size();
        if(k==Right||k==Down)focus=(focus+1)%options.size();
        if(k==Confirm)return focus;
    }
}
void ConsoleUI::table(const Firewall& wall,int money,const std::vector<Card>& hand,
 const std::vector<int>& order,long long sum,long long mult,long long extra,int active,int lift,
 const std::string& message,int focus,bool finalView,long long shownDamage,int resolutionPhase,int animationTick)const {
    AsciiStage a;
    int frame = animated ? static_cast<int>(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count() / GameRules::IdleFrameMs % 10000) : 0;
    a.background(frame);
    int stage = 0;
    for (int i = 1; i < GameRules::RoundCount; ++i) {
        if (wall.maxHp >= GameRules::RoundHealth[i]) { stage = i; }
    }
    a.fortress(frame,stage,wall.hp==0);
    a.text(3,2,"SECTOR "+std::to_string(stage+1)+" / INTEGRITY "+std::to_string(wall.hp)+" / "+std::to_string(wall.maxHp),159);
    a.text(a.w-32,2,"TURNS "+std::to_string(wall.turns)+"   CREDITS "+std::to_string(money),226);
    a.meter(a.h/4+7,wall.hp,wall.maxHp,(std::min)(60,a.w/2));
    int metrics=(std::max)(a.h/4+8,a.h/2-6);
    long long total=sum*mult+extra;
    if(finalView) {
        int panelY=metrics;
        a.box(3,panelY,a.w-6,a.h-panelY-4,45);
        bool merging = resolutionPhase == 2;
        a.center(panelY+1,merging?"MERGE UNUSED CARDS":"FINAL DAMAGE CONFIRMED",merging?159:226);
        long long damage=shownDamage<0?total:shownDamage;
        std::string label=merging?std::to_string(sum)+" + "+std::to_string(extra):"ALL COMBO SEGMENTS RESOLVED";
        a.score(a.w/2,panelY+3,label,damage,226);
        int y=panelY+5;
        if(merging) {
            int width=static_cast<int>(std::to_string(damage).size())*6-1;
            int x=a.w/2+width/2+4-(std::min)(3,animationTick/6);
            a.text(x,y+3,"[ + "+std::to_string(extra)+" ]",159);
            a.text(x,y+5,animationTick<16?"<< MERGE":"= APPLIED",45);
        }
        int logY=y+10;
        if(logY+3<a.h-7) {
            a.center(logY,merging?"[OK] COMBOS   > ADD UNUSED":"[OK] COMBOS   [OK] UNUSED   [OK] TOTAL",45);
            a.center(logY+2,"0x7F :: ATTACK BUFFER READY :: SECURITY OVERRIDE",239);
            int length=(std::min)(56,a.w-14);
            a.meter(logY+4,damage,total,length);
        }
        a.center(a.h-6,message,159);
        a.present(animated);return;
    }
    int centers[]={a.w/2-a.w/4,a.w/2,a.w/2+a.w/4};
    const char* labels[]={"CURRENT PACKET","MULTIPLIER","TOTAL DAMAGE"};
    long long values[]={sum,mult,total};int tones[]={159,213,226};
    for(int i=0;i<3;++i) {
        a.score(centers[i],metrics,labels[i],values[i],tones[i]);
    }
    if(active>=0) {
        auto it=std::find(order.begin(),order.end(),active);
        int dx=5-(std::min)(4,animationTick);
        int packetX=centers[0]+static_cast<int>(std::to_string(sum).size())*3+dx;
        a.text(packetX,metrics+5,"[ +"+std::to_string(hand[active].attack())+" ]",159);
        if(it!=order.begin() && it!=order.end()) {
            const Card& previous=hand[*(it-1)];
            std::string operand=previous.joker||hand[active].joker?"HOLD":previous.suit==hand[active].suit?"+1":previous.number==hand[active].number?"x2":"RESET x1";
            a.text(centers[1]+static_cast<int>(std::to_string(mult).size())*3+dx,metrics+5,"[ "+operand+" ]",213);
        }
    }
    int count=static_cast<int>(hand.size());
    int baseline=a.h-16,gap=2,cw=(std::min)(28,(a.w-10-(count-1)*gap)/count);
    int start=(a.w-(cw+gap)*count+gap)/2;
    a.clip(a.h-4);
    for(int i=0;i<static_cast<int>(hand.size());++i) {
        auto it=std::find(order.begin(),order.end(),i);bool selected=it!=order.end();
        int x=start+i*(cw+gap),y=baseline-((selected||focus==i)?5:0)-(active==i?lift:0);
        a.card(x,y,cw,15,hand[i],focus==i,selected?"SLOT "+std::to_string(it-order.begin()+1):"",active==i);
        if(active==i)a.text(x,y-1,"[ INJECTING ]",45);
    }
    a.clip(a.h);
    if(active>=0) {
        a.box(a.w/2-34,5,68,4,45);
        a.text(a.w/2-31,6,"card["+std::to_string(active+1)+"].inject(payload);",45);
        a.text(a.w/2-31,7,lift%2?"payload.execute(); // ACCESS OVERRIDE":"checksum.verify(); // COMPILING CHAIN",159);
    }

    std::string route="ROUTE ";int prev=-1;
    for(int i:order) {
        if(prev>=0)route+=hand[prev].joker||hand[i].joker?" WILD ":hand[prev].suit==hand[i].suit?" +1 ":hand[prev].number==hand[i].number?" x2 ":" BREAK ";
        route+="["+std::to_string(i+1)+"]";prev=i;
    }
    a.center(a.h-3,route,159);
    int bx=a.w-26;
    a.box(bx,5,23,7,focus==static_cast<int>(hand.size())?226:45,focus==static_cast<int>(hand.size())?23:234);
    a.text(bx+3,7,focus==static_cast<int>(hand.size())?"> RUN PAYLOAD <":"RUN PAYLOAD",focus==static_cast<int>(hand.size())?226:45,focus==static_cast<int>(hand.size())?23:234);
    a.text(bx+4,9,"SPACE / ENTER",231,focus==static_cast<int>(hand.size())?23:234);
    a.center(a.h-2,"ARROWS MOVE | SPACE SELECT | DOWN RUN | SPACE DURING ANIMATION: FAST FORWARD",245);
    // 계산 상태는 카드와 겹치지 않도록 상단에 표시합니다.
    a.center(4,message,active>=0?226:250);
    a.present(animated);
}

// 카드 3장과 설명을 가로로 진열하며 아래 행은 다음 라운드 버튼입니다.
int ConsoleUI::shopMenu(int money,const std::vector<Card>& cards,const std::vector<std::string>& labels,
 const std::vector<int>& prices,const std::vector<bool>& sold)const {
    int focus=0;
    for(;;) {
        AsciiStage a;a.background();
        a.center(3,"[ THE BLACK MARKET / PROGRAM UPGRADES ]",159);
        a.center(5,"CREDITS $"+std::to_string(money)+"  /  EACH OFFER MODIFIES ITS DISPLAYED CARD",226);
        int gap=(std::max)(6,a.w/15),cw=(std::min)(30,(a.w-2*gap-12)/3);
        int start=(a.w-(3*cw+2*gap))/2;
        int y=(std::max)(10,a.h/2-10);
        for(int i=0;i<3;++i) {
            int x=start+i*(cw+gap),top=y-(focus==i?2:0);
            a.card(x,top,cw,15,cards[i],focus==i,sold[i]?"SOLD OUT":"AVAILABLE");
            std::string name=labels[i];
            a.text(x+(cw-static_cast<int>(name.size()))/2,y+17,name,159);
            std::string price=sold[i]?"[ SOLD ]":"$"+std::to_string(prices[i]);
            a.text(x+(cw-static_cast<int>(price.size()))/2,y+19,price,sold[i]?240:money>=prices[i]?226:197);
        }
        a.center(a.h-7,focus==3?">>> [ NEXT FIREWALL ] <<<":"[ NEXT FIREWALL ]",focus==3?226:159);
        a.center(a.h-4,"LEFT / RIGHT: CHOOSE   DOWN: NEXT   UP: CARDS   SPACE / ENTER: CONFIRM",245);
        a.present(animated);
        int k=key();
        if(k==Down)focus=3;
        else if(k==Up)focus=focus==3?0:focus;
        else if(k==Left)focus=(focus+3)%4;
        else if(k==Right)focus=(focus+1)%4;
        else if(k==Confirm)return focus;
    }
}

// 카드 선택 화면의 상단 파이어월을 유지하고, 하단만 계산 패널로 교체합니다.
// 확정된 구간을 다시 계산하지 않습니다. 미사용 피해만 옆에 더하고 결과를 유지합니다.
void ConsoleUI::finalDamage(const Firewall& wall, int money, const std::vector<Card>& hand,
 const std::vector<int>& order, long long sum, long long mult, long long extra,
 const std::string& receipt, long long unused) const
{
    if (unused < 0) { unused = extra; }
    long long total = sum * mult + extra;
    if (unused > 0) {
        int frames = animated ? 24 : 1;
        for (int tick = 0; tick < frames; ++tick) {
            bool pending = tick < frames * 2 / 3;
            table(wall, money, hand, order, total - unused, 1, unused,
                  -1, 0, "MERGE UNUSED CARDS / " + receipt, -1, true,
                  pending ? total - unused : total, 2, tick);
            pause(35);
        }
    }
    table(wall, money, hand, order, sum, mult, extra, -1, 0,
          "PRESS ANY KEY TO APPLY / " + receipt, -1, true, total, 3);
    pause(900);
    waitAny();
}
