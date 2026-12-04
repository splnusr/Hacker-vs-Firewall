#include "WinCompat.h"
#include "AsciiStage.h"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <windows.h>
AsciiStage::AsciiStage():w(130),h(42) {
    CONSOLE_SCREEN_BUFFER_INFO i{};
    if(GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE),&i)) {
        w=i.srWindow.Right-i.srWindow.Left+1; h=i.srWindow.Bottom-i.srWindow.Top+1;
    }
    w=(std::max)(20,(std::min)(w,300)); h=(std::max)(10,(std::min)(h-2,100));
    cells.resize(w*h);
}
void AsciiStage::text(int x,int y,const std::string&s,int fg,int bg) {
    for(char c:s) {if(x>=0&&x<w&&y>=0&&y<h&&y<clipBottom) cells[y*w+x]={c,fg,bg}; ++x;}
}
void AsciiStage::center(int y,const std::string&s,int fg) {text((w-static_cast<int>(s.size()))/2,y,s,fg);}
void AsciiStage::box(int x,int y,int width,int height,int fg,int bg) {
    if(width<2||height<2)return;
    text(x,y,"+"+std::string(width-2,'-')+"+",fg,bg);
    for(int k=1;k<height-1;++k)text(x,y+k,"|"+std::string(width-2,' ')+"|",fg,bg);
    text(x,y+height-1,"+"+std::string(width-2,'-')+"+",fg,bg);
}
void AsciiStage::number(int x,int y,long long n,int fg) {
    static const char* digits[10][7]={
      {" ### ","## ##","## ##","## ##","## ##","## ##"," ### "},
      {"  ## "," ### ","  ## ","  ## ","  ## ","  ## ","#####"},
      {" ### ","## ##","   ##","  ## "," ##  ","##   ","#####"},
      {"#### ","   ##","   ##"," ### ","   ##","   ##","#### "},
      {"   ##","  ###"," ## #","##  #","#####","   ##","   ##"},
      {"#####","##   ","##   ","#### ","   ##","## ##"," ### "},
      {" ### ","##   ","##   ","#### ","## ##","## ##"," ### "},
      {"#####","   ##","   ##","  ## ","  ## "," ##  "," ##  "},
      {" ### ","## ##","## ##"," ### ","## ##","## ##"," ### "},
      {" ### ","## ##","## ##"," ####","   ##","   ##"," ### "}};
    for(char c:std::to_string(n)) {
        if(c>='0'&&c<='9')for(int r=0;r<7;++r)text(x,y+r,digits[c-'0'][r],fg);
        x+=6;
    }
}
// 전투와 상점에서 같은 크기의 카드와 무늬를 재사용합니다.
// 제목과 큰 숫자를 같은 기준으로 정렬합니다.
void AsciiStage::score(int centerX, int y, const std::string& label, long long value, int color)
{
    text(centerX - static_cast<int>(label.size()) / 2, y, label, color);
    int width = static_cast<int>(std::to_string(value).size()) * 6 - 1;
    number(centerX - width / 2, y + 2, value, color);
}

// 체력, 접속 진행도, 피해 확인에 쓰는 공통 막대입니다.
void AsciiStage::meter(int y, long long value, long long maximum, int width, int color)
{
    maximum = (std::max)(1LL, maximum);
    value = (std::max)(0LL, (std::min)(value, maximum));
    int filled = static_cast<int>(value * width / maximum);
    center(y, "[" + std::string(filled, '#') + std::string(width - filled, '.') + "]", color);
}

void AsciiStage::card(int x,int y,int width,int height,const Card& c,bool focus,const std::string& tag,bool firing) {
    static const int colors[]={45,204,141,120};
    static const char* names[]={"DIAMOND","HEART","SPADE","CLUB"};
    static const char* shapes[4][7]={
        {"    /\\    ","   /##\\   ","  /####\\  "," <######> ","  \\####/  ","   \\##/   ","    \\/    "},
        {"  __  __  "," /##\\/##\\ ","|########|"," \\######/ ","  \\####/  ","   \\##/   ","    \\/    "},
        {"    /\\    ","   /##\\   ","  /####\\  "," /######\\ ","(###/\\###)","    ||    ","  __||__  "},
        {"   .--.   ","  (####)  ",".--.##.--.","(########)"," '--##--' ","    ||    ","  __||__  "}};
    int color=firing?226:c.joker?220:colors[c.suit];
    box(x+1,y+1,width,height,237,235);
    box(x,y,width,height,focus?231:color,235);
    if(c.effect!=Effect::None||c.power>c.number) {
        text(x,y,"+"+std::string(width-2,'=')+"+",226,235);
        text(x,y+height-1,"+"+std::string(width-2,'=')+"+",226,235);
    }
    text(x+2,y+1,c.joker?"JOKER / WILD":std::to_string(c.number)+" / "+names[c.suit],color,235);
    const char* wild[]={" /\\    /\\ ","(  \\__/  )"," \\  **  / ","  | <> |  ","  | -- |  ","   \\__/   ","  W I L D "};
    for(int r=0;r<7;++r)text(x+(width-10)/2,y+3+r,c.joker?wild[r]:shapes[c.suit][r],color,235);
    text(x+2,y+height-4,"POWER "+std::to_string(c.attack()),231,235);
    text(x+2,y+height-3,c.joker?"ANY LINK":c.effect!=Effect::None?"MODIFIED":c.power>c.number?"UPGRADED":"STANDARD",c.effect!=Effect::None?213:245,235);
    if(!tag.empty())text(x+2,y+height-2,tag,159,235);
    if(focus)text(x+(width-13)/2,y-1,">>> FOCUS <<<",226);
}
void AsciiStage::background(int frame) {
    for(int y=2;y<h-2;++y)for(int x=2;x<w-2;++x) {
        if((x*13+y*31+frame*7)%127==0)text(x,y,".",238);
        if(y>h*2/3&&(x+y*2)%12==0)text(x,y,"/",237);
    }
    box(0,0,w,h,24);text(3,0," HACKER vs FIREWALL ",159);
}
void AsciiStage::fortress(int frame,int stage,bool broken) {
    int cx=w/2,cy=(std::max)(9,h/4),radius=(std::min)(w/4,30);
    int tone=stage==3?208:stage==2?197:stage==1?141:45;
    for(int y=-5;y<=5;++y)for(int x=-radius;x<=radius;++x) {
        int r=std::abs(x)+std::abs(y)*3;
        bool edge=r==radius||r==radius-1||r==radius-7||r==radius-8;
        if(edge&&(!broken||(x*17+y*11+frame+200)%5<2))text(cx+x+(broken?(x<0?-(frame%24)/3:(frame%24)/3):0),cy+y, x*y>=0?"/":"\\",tone);
        if(std::abs(y)==4&&std::abs(x)<radius-12)text(cx+x,cy+y,"=",24);
    }
    const char* core[]={"   .--------.   ","  /  [####]  \\  "," <   |CORE|   > ","  \\  [####]  /  ","   '--------'   "};
    for(int y=0;y<5;++y)if(!broken||y%2==frame%2)text(cx-8,cy-2+y,core[y],broken?231:tone);
    // 위아래 라인이 반대 방향으로 이동하며 밝기가 천천히 바뀝니다.
    int shift = frame % 9;
    for (int x = 4; x < w - 4; x += 9) {
        int index = (x - 4) / 9;
        int brightness = (index + frame / 2) % 5 == 0 ? 231 : tone;
        int len = 1 + (index + frame / 3) % 4;
        if (x + shift + len < w - 3) { text(x + shift, cy - 6, std::string(len, '='), brightness); }
        if (x + 8 - shift + len < w - 3) { text(x + 8 - shift, cy + 6, std::string(len, '='), brightness); }
    }
}
void AsciiStage::present(bool color)const {
    std::string s=color?"\033[H\033[0m\033[2K\n":"\n";int fg=-1,bg=-1;
    s.reserve(static_cast<size_t>(w)*h*3);
    for(int y=0;y<h;++y) {
        for(int x=0;x<w;++x) {auto c=cells[y*w+x];if(color&&(fg!=c.fg||bg!=c.bg)) {
            s+="\033[38;5;"+std::to_string(c.fg)+";48;5;"+std::to_string(c.bg)+"m";fg=c.fg;bg=c.bg;
        }s+=c.ch;}if(y<h-1)s+='\n';
    }
    if(color) { s+="\033[0m"; }
    std::cout<<s<<std::flush;
}

// ASCII 알파벳을 확대합니다. glitch는 실제 난수가 아닌 프레임 기반 화면 효과입니다.
void AsciiStage::banner(int y,const std::string& word,int color,int glitch,bool fill) {
    const std::string letters="FIREWALHCKSGNTD";
    static const char* glyphs[15][7]={
      {"#####","#    ","#    ","#### ","#    ","#    ","#    "},
      {"#####","  #  ","  #  ","  #  ","  #  ","  #  ","#####"},
      {"#### ","#   #","#   #","#### ","# #  ","#  # ","#   #"},
      {"#####","#    ","#    ","#### ","#    ","#    ","#####"},
      {"#   #","#   #","#   #","# # #","# # #","## ##","#   #"},
      {" ### ","#   #","#   #","#####","#   #","#   #","#   #"},
      {"#    ","#    ","#    ","#    ","#    ","#    ","#####"},
      {"#   #","#   #","#   #","#####","#   #","#   #","#   #"},
      {" ####","#    ","#    ","#    ","#    ","#    "," ####"},
      {"#   #","#  # ","# #  ","##   ","# #  ","#  # ","#   #"},
      {" ####","#    ","#    "," ### ","    #","    #","#### "},
      {" ### ","#   #","#    ","# ###","#   #","#   #"," ### "},
      {"#   #","##  #","##  #","# # #","#  ##","#  ##","#   #"},
      {"#####","  #  ","  #  ","  #  ","  #  ","  #  ","  #  "},
      {"#### ","#   #","#   #","#   #","#   #","#   #","#### "}};
    int scale=fill?(std::max)(1,(w-8)/static_cast<int>(word.size()*6)):(w>=130?2:1);
    if(!fill && static_cast<int>(word.size()*6)*scale>w-6)scale=1;
    int vertical=fill?(std::max)(1,(std::min)(3,(h-8)/7)):1;
    for(int r=0;r<7;++r) {
        std::string line;
        for(char c:word) {
            size_t index=letters.find(c);
            std::string row=index==std::string::npos?"     ":glyphs[index][r];
            for(char pixel:row)for(int k=0;k<scale;++k)line+=pixel;
            line+=std::string(scale,' ');
        }
        if(glitch>0)for(int x=0;x<static_cast<int>(line.size());++x)
            if((x*13+r*23+glitch*17)%19<3)line[x]="#%_/01"[(x+r+glitch)%6];
        int shift=glitch&&r%3==0?(glitch%5)-2:0;
        for(int repeat=0;repeat<vertical;++repeat)
            text((w-static_cast<int>(line.size()))/2+shift,y+r*vertical+repeat,line,color);
    }
}
// 아래 코드는 실행하지 않는 허구의 게임용 문자열입니다.
void AsciiStage::code(int frame,int top,int rows,int color) {
    static const char* lines[]={
      "packet.inject(payload);             // bypass firewall gate",
      "0x7F >> 0xA1 :: AUTH_KEY = [ NULL ] :: route.unlock()",
      "if (signature.match()) { access = OVERRIDE; }",
      "root@ghost:~$ run --payload CHAIN --target CORE",
      "for (int i=0; i<layers; ++i) decrypt(sector[i]);",
      "[SYS] handshake accepted // credentials rewritten",
      "cipher.swap(0xFF); checksum.rebuild(); gate.open();",
      "[INJECT] virtual_shell :: privilege = HACKER;"};
    int columns=(std::max)(1,w/70);
    for(int r=0;r<rows;++r)for(int c=0;c<columns;++c) {
        std::string line=lines[(r+c+frame/3)%8];
        int count=(frame*3+r*11)%static_cast<int>(line.size()+1);
        text(4+c*(w/columns),top+r,line.substr(0,count),r%4==0?color:239);
    }
}
