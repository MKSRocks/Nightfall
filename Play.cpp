#include "Source/Nightfall/Run.h"
#include <iostream>
using namespace Night;
int main(){
    Run g;
    std::cout<<"NIGHTFALL / BLACKWATER LINE\nThe last train carries the dead. Tonight your sister is on the manifest. She is still breathing.\n";
    while(g.stage!=Win && g.stage!=Loss){
        if(g.stage==Intro)std::cout<<"1 Board the train\n";
        if(g.stage==Camp)std::cout<<"Recover 44 HP each. Upgrade 1 Ren / 2 Mio / 3 Aya\n";
        if(g.stage==Choice)std::cout<<"A boy holds a ticket cut from the Ferryman's heart.\n1 Rescue him and heal everyone / 2 Tear ticket and weaken the boss\n";
        if(g.stage==Fight){
            std::cout<<"\n"<<rooms[g.room]<<" | Round "<<g.round<<" | Charge "<<g.chain<<" | Meds "<<g.heals<<"\n";
            for(int i=0;i<3;i++)if(g.life[i])std::cout<<i+1<<" "<<foes[g.id(i)].name<<" HP "<<g.life[i]<<" weak to "<<names[g.weak(i)]<<(g.heavy(i)?" HEAVY":"")<<" targets "<<names[g.aim(i)]<<"\n";
            for(int i=0;i<3;i++)std::cout<<(g.actor==i?" > ":"   ")<<names[i]<<" HP "<<g.hp[i]<<"\n";
            std::cout<<"1-3 strike / 4 guard / 5 heal / 6 burst (2+ charge)\n";
        }
        char key;
        if(!(std::cin>>key)||key=='q')return 0;
        if(!g.act(key-'0'))std::cout<<"Unavailable. Choose again.\n";
    }
    std::cout<<(g.stage==Loss?"Your name appears in ink.":g.route==1?"Dawn. Your sister wakes. The boy asks her to teach him to whistle.":"Dawn. Your sister wakes. Every night a child's ticket slides under the door.")<<"\n";
}
