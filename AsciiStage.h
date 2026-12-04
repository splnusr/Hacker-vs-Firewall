#pragma once
#include <string>
#include <vector>
#include "Card.h"
// 터미널 한 칸씩 문자와 색상을 저장한 뒤 한 번에 출력합니다.
class AsciiStage {
    struct Cell { char ch=' '; int fg=250; int bg=234; };
    std::vector<Cell> cells;
    int clipBottom=100000;
public:
    int w, h;
    AsciiStage();
    void clip(int bottom) {clipBottom=bottom;}
    void text(int x,int y,const std::string& s,int fg=250,int bg=234);
    void center(int y,const std::string& s,int fg=250);
    void box(int x,int y,int width,int height,int fg=31,int bg=234);
    void number(int x,int y,long long value,int fg=159);
    void score(int centerX,int y,const std::string& label,long long value,int color);
    void meter(int y,long long value,long long maximum,int width,int color=45);
    void banner(int y,const std::string& word,int color=159,int glitch=0,bool fill=false);
    void code(int frame,int top,int rows,int color=45);
    void card(int x,int y,int width,int height,const Card& c,bool focus=false,const std::string& tag="",bool firing=false);
    void background(int frame=0);
    void fortress(int frame,int stage=0,bool broken=false);
    void present(bool color) const;
};
