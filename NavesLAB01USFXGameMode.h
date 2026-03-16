// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NavesLAB01USFXGameMode.generated.h"

class AEnemigo;
class APawn;

UCLASS(MinimalAPI)
class ANavesLAB01USFXGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANavesLAB01USFXGameMode();

protected:
    virtual void BeginPlay() override;

   
    UPROPERTY()
    TArray<AEnemigo*> AEnemigos;

    UPROPERTY()
    APawn* PlayerPawn;

    FTimerHandle TimerFormacion;
    FTimerHandle TimerRetorno;

    UFUNCTION()
    void FormarNavesFrentePawn();

    UFUNCTION()
    void RetornarMovimiento();
};



