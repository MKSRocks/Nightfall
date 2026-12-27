#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Run.h"
#include "NightMode.generated.h"

UCLASS()
class ANightMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ANightMode();
};

UCLASS()
class ANightHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    Night::Run Game;
    FString Note;
    void SaveRun();
};
