#pragma once
namespace Night {
struct Foe { const char* name; int life, power, weak, tactic; };
inline constexpr Foe foes[] = {
    {"Ash Hound",55,11,1,0},{"Mirror Nun",66,13,2,1},{"Salt Knight",78,15,0,2},
    {"Bell Thief",58,17,2,0},{"Paper Wyrm",92,16,1,1},{"The Last Ferryman",198,21,0,2}
};
inline constexpr const char* names[]={"REN   /   EMBER","MIO   /   TIDE","AYA   /   VOLT"};
inline constexpr const char* rooms[]={"Floodgate","Salt Chapel","Bell Foundry","Black Pier","Terminal Zero"};
inline constexpr int waves[][3]={{0,1,-1},{2,0,-1},{3,4,-1},{1,2,3},{5,-1,-1}};
inline constexpr int cap[]={108,94,88};
enum Stage { Intro, Fight, Camp, Choice, Win, Loss };
struct Run {
    Stage stage=Intro;
    int room=0, hp[3]={108,94,88}, gear[3]={}, life[3]={}, actor=0,target=0;
    int chain=0, round=1, ward=-1, heals=2, route=0, last=-1, damage=0;
    int id(int i) const { return waves[room][i]; }
    int weak(int i) const { return id(i)==5 ? (round-1)%3 : foes[id(i)].weak; }
    int aim(int i) const {
        int best=-1, score=-10000;
        for(int j=0;j<3;j++) if(hp[j]>0){
            int value=-hp[j]+(j==weak(i)?24:0)+(j==ward?-50:0);
            if(foes[id(i)].tactic==1) value+=gear[j]*20;
            if(value>score){best=j;score=value;}
        }
        return best;
    }
    bool heavy(int i) const {return (round+i)%3==0;}
    void begin(){
        stage=Fight; round=1; chain=0; ward=-1; last=-1; target=0; actor=0; heals=2;
        for(int i=0;i<3;i++) life[i]=id(i)<0?0:foes[id(i)].life;
        if(room==4 && route==2) life[0]-=44;
    }
    void advance(){
        do { ++actor; } while(actor<3 && !hp[actor]);
        if(actor<3) return;
        for(int i=0;i<3;i++) if(life[i]){
            int j=aim(i);
            if(j<0) break;
            int hit=foes[id(i)].power*(heavy(i)?2:1);
            if(ward==j) hit/=4;
            hp[j]=hp[j]>hit?hp[j]-hit:0;
        }
        ward=-1; ++round; actor=0;
        while(actor<3 && !hp[actor]) ++actor;
        if(actor==3){stage=Loss;actor=0;}
    }
    // 1..3 strike or select, 4 guard, 5 heal, 6 discharge.
    bool act(int key){
        if(key<1 || key>6) return false;
        if(stage==Intro){if(key!=1)return false;begin();return true;}
        if(stage==Choice){
            if(key>2)return false;
            route=key;
            if(route==1)for(int i=0;i<3;i++)hp[i]=cap[i];
            begin();return true;
        }
        if(stage==Camp){
            if(key>3)return false;
            ++gear[key-1]; ++room;
            for(int i=0;i<3;i++){hp[i]+=44;if(hp[i]>cap[i])hp[i]=cap[i];}
            if(room==2)stage=Choice;else begin();
            return true;
        }
        if(stage!=Fight)return false;
        last=-1;
        if(key<=3){
            int i=key-1;
            if(!life[i])return false;
            bool match=weak(i)==actor;
            damage=16+gear[actor]*5+(match?16:0);
            last=i;life[i]=life[i]>damage?life[i]-damage:0;
            if(match && chain<3)++chain;
        } else if(key==4){
            if(ward==actor)return false;
            ward=actor;
        } else if(key==5){
            if(!heals)return false;
            int j=0;
            for(int i=1;i<3;i++)if(cap[i]-hp[i]>cap[j]-hp[j])j=i;
            if(hp[j]==cap[j])return false;
            hp[j]+=42;if(hp[j]>cap[j])hp[j]=cap[j];--heals;
        } else {
            if(chain<2)return false;
            for(int& n:life)n=n>chain*19?n-chain*19:0;
            chain=0;
        }
        if(!life[0]&&!life[1]&&!life[2])stage=room==4?Win:Camp;
        else advance();
        return true;
    }
};
}
