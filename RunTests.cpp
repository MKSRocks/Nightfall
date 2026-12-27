#include "../Source/Nightfall/Run.h"
#include <cassert>
#include <cstdio>
#include <string>
using namespace Night;
int main(){
    for(int path:{1,2}){
        Run g;
        std::string replay;
        for(int n=0;n<200 && g.stage!=Win && g.stage!=Loss;n++){
            int key=1;
            if(g.stage==Choice)key=path;
            if(g.stage==Camp)key=g.room%3+1;
            if(g.stage==Fight){
                int best=-1;
                for(int j=0;j<3;j++)if(g.life[j]){
                    int score=(g.weak(j)==g.actor?100:0)+200-g.life[j];
                    if(score>best){best=score;key=j+1;}
                }
                if(g.chain>=2)key=6;
            }
            assert(g.act(key));replay+=char('0'+key);
        }
        printf("route %d: %s stage %d\n",path,replay.c_str(),int(g.stage));
        assert(g.stage==Win && g.route==path);
        Run copy;
        for(char k:replay)assert(copy.act(k-'0'));
        assert(copy.stage==Win && copy.route==path);
    }
    Run g;g.act(1);assert(!g.act(3)&&!g.act(6));
    for(int n=0;n<100 && g.stage==Fight;n++)assert(g.act(4));
    assert(g.stage==Loss);
    g=Run();g.act(1);g.hp[1]=0;assert(g.act(5)&&g.hp[1]==42);
    puts("PASS");
}
