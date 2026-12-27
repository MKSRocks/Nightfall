#include "NightMode.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

ANightMode::ANightMode(){ HUDClass=ANightHUD::StaticClass(); DefaultPawnClass=nullptr; }
static FString Slot(){return FPaths::ProjectSavedDir()/TEXT("Nightfall-v1.txt");}
void ANightHUD::BeginPlay(){
    Super::BeginPlay();
    FString History;
    if(FFileHelper::LoadFileToString(History,*Slot()) && History.Len()<4096){
        for(TCHAR C:History){
            if(!Game.act(C-'0')){Game=Night::Run();Note.Reset();break;}
            Note.AppendChar(C);
        }
    }
}
void ANightHUD::SaveRun(){FFileHelper::SaveStringToFile(Note,*Slot());}
void ANightHUD::Tick(float DeltaSeconds){
    Super::Tick(DeltaSeconds);
    if(!PlayerOwner)return;
    if(PlayerOwner->WasInputKeyJustPressed(EKeys::R) && PlayerOwner->IsInputKeyDown(EKeys::LeftShift)){
        Game=Night::Run();Note.Reset();SaveRun();return;
    }
    const FKey Keys[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six};
    for(int i=0;i<6;i++)if(PlayerOwner->WasInputKeyJustPressed(Keys[i]) && Game.act(i+1)){
        Note.AppendChar(TCHAR('1'+i));SaveRun();break;
    }
}
void ANightHUD::DrawHUD(){
    Super::DrawHUD();
    if(!Canvas)return;
    using namespace Night;
    const float S=FMath::Min(Canvas->SizeX/1280.f,Canvas->SizeY/720.f);
    const float X=(Canvas->SizeX-1280*S)/2,Y=(Canvas->SizeY-720*S)/2;
    const FLinearColor Ink(.009f,.012f,.04f),Panel(.03f,.044f,.095f),Mint(.23f,.96f,.77f),
        Gold(1,.66f,.26f),Red(1,.21f,.31f),White(.85f,.91f,1),Dim(.36f,.47f,.67f);
    DrawRect(Ink,0,0,Canvas->SizeX,Canvas->SizeY);
    auto box=[&](float x,float y,float w,float h,FLinearColor c){DrawRect(c,X+x*S,Y+y*S,w*S,h*S);};
    auto txt=[&](float x,float y,FString t,FLinearColor c,float size=1.2f){
        DrawText(t,c,X+x*S,Y+y*S,GEngine->GetMediumFont(),size*S,false);};
    auto str=[](const char* t){return FString(UTF8_TO_TCHAR(t));};
    txt(52,32,TEXT("N I G H T F A L L    /    BLACKWATER LINE"),Mint);
    txt(950,32,TEXT("SHIFT + R    NEW RUN"),Dim);
    box(52,80,1176,2,Panel);
    for(int i=0;i<5;i++)box(52+i*236,94,228,4,i<=Game.room?Gold:Panel);
    if(Game.stage!=Fight){
        for(int i=0;i<64;i++){
            float w=FMath::Sqrt(4096.f-(i-32)*(i-32)*4.f);
            box(1024-w,145+i*2,2*w,2,Gold);
        }
        for(int i=0;i<35;i++){
            float h=24+(i*47)%106;
            box(52+i*33,344-h,31,h,Panel);
            box(58+i*33,356,6,12+(i*31)%62,Panel);
        }
        box(52,344,1176,3,Mint);
        FString title,story,action;
        switch(Game.stage){
        case Intro:
            title=TEXT("The last train carries the dead.");
            story=TEXT("Tonight, your sister's name appeared on the manifest. She is still breathing.");
            action=TEXT("[1]   Board the train");break;
        case Camp:
            title=TEXT("Signal clear   /   ")+str(rooms[Game.room]);
            story=TEXT("Recover 44 HP each. Bind a brass tooth to one weapon for +5 strike damage.");
            action=TEXT("[1]   Ren's blade       [2]   Mio's fan       [3]   Aya's coil");break;
        case Choice:
            title=TEXT("One ticket. Two names.");
            story=TEXT("A boy clutches a ticket made of the Ferryman's heart. Tear it and he stays here.");
            action=TEXT("[1]   Bring him aboard / full heal     [2]   Tear ticket / boss loses 44 HP");break;
        case Win:
            title=TEXT("Dawn   /   ")+FString(Game.route==1?TEXT("Four fares paid"):TEXT("An empty seat"));
            story=Game.route==1?TEXT("Your sister wakes. The boy asks her to teach him how to whistle."):
                TEXT("Your sister wakes. Every night, a child's ticket slides under the door.");
            action=TEXT("THE END    /    Shift + R to replay");break;
        default:
            title=TEXT("Your name appears in ink.");story=TEXT("The Ferryman closes his ledger.");
            action=TEXT("Shift + R to try again");
        }
        txt(52,442,title,White,2.1f);txt(52,520,story,Dim);txt(52,610,action,Mint);return;
    }
    txt(52,119,str(rooms[Game.room]),White,1.8f);
    txt(770,128,FString::Printf(TEXT("ROUND %02d    CHAIN %d/3    MEDS %d"),Game.round,Game.chain,Game.heals),Gold);
    for(int i=0;i<3;i++){
        float x=52+i*396;
        if(Game.life[i]){
            box(x,190,376,176,Panel);
            txt(x+16,206,FString::Printf(TEXT("[%d]  "),i+1)+str(foes[Game.id(i)].name),White);
            box(x+16,249,340.f*Game.life[i]/foes[Game.id(i)].life,6,Red);
            txt(x+16,268,FString::Printf(TEXT("%d HP   /   weak to %s"),Game.life[i],*str(names[Game.weak(i)]).Left(3)),Gold);
            txt(x+16,312,FString(Game.heavy(i)?TEXT("HEAVY > "):TEXT("Aim > "))+str(names[Game.aim(i)]).Left(3),Game.heavy(i)?Red:Dim);
        }
        box(x,408,376,116,Panel);
        box(x,408,376,4,i==Game.actor?Mint:Panel);
        txt(x+16,424,str(names[i])+FString::Printf(TEXT("   +%d"),Game.gear[i]*5),i==Game.actor?Mint:White);
        txt(x+16,460,FString::Printf(TEXT("%d / %d   %s"),Game.hp[i],cap[i],Game.ward==i?TEXT("GUARD"):TEXT("")),Dim);
        box(x+16,500,340.f*Game.hp[i]/cap[i],6,Mint);
    }
    txt(52,557,TEXT("ACTING   /   ")+str(names[Game.actor]),Mint);
    txt(52,603,TEXT("[1-3] Strike     [4] Move guard to self     [5] Heal ally     [6] Chain burst (2+)"),White);
    txt(52,655,TEXT("Match weaknesses to charge. Enemies act after the party and may retarget."),Dim);
}
