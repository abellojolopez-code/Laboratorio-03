// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesLAB01USFXGameMode.h"
#include "NavesLAB01USFXPawn.h"
#include "Enemigo.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"

ANavesLAB01USFXGameMode::ANavesLAB01USFXGameMode()
{
	// set default pawn class to our character class
	DefaultPawnClass = ANavesLAB01USFXPawn::StaticClass();
}

void ANavesLAB01USFXGameMode::BeginPlay()
{
    Super::BeginPlay();

    UWorld* World = GetWorld();
    if (!World) return;

    // Spawn 20 naves
    for (int32 i = 0; i < 20; i++)
    {
        FVector UbicacionSpawn(
            FMath::RandRange(-600, 600),
            FMath::RandRange(-600, 600),
            150
        );
        AEnemigo* NuevaNave = World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), UbicacionSpawn, FRotator::ZeroRotator);

        if (NuevaNave)
        {
            NuevaNave->bMovimientoAutonomo = true; // movimiento libre
            AEnemigos.Add(NuevaNave);
        }
    }

    // Obtener Pawn jugador
    PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

    // Después de 5 segundos, llamar a FormarNavesFrentePawn
    GetWorldTimerManager().SetTimer(TimerFormacion, this, &ANavesLAB01USFXGameMode::FormarNavesFrentePawn, 5.0f, false);
}

void ANavesLAB01USFXGameMode::Tick(float DeltaTime)
{
}

void ANavesLAB01USFXGameMode::FormarNavesFrentePawn()
{
    if (!PlayerPawn) return;

    FVector BaseLocation = PlayerPawn->GetActorLocation() + PlayerPawn->GetActorForwardVector() * 500.0f;

    int Index = 0;
    for (AEnemigo* Nave : AEnemigos)
    {
        if (Nave)
        {
            FVector Offset = FVector((Index % 5) * 200, (Index / 5) * 200, 0);
            Nave->PosicionDestinoGameMode = BaseLocation + Offset;
            Nave->bMovimientoAutonomo = false; // seguir destino fijo
            Index++;
        }
    }

    // Después de otros 5 segundos, volver al movimiento original
    GetWorldTimerManager().SetTimer(TimerRetorno, this, &ANavesLAB01USFXGameMode::RetornarMovimiento, 5.0f, false);
}
void ANavesLAB01USFXGameMode::RetornarMovimiento()
{
    for (AEnemigo* Nave : AEnemigos)
    {
        if (Nave)
        {
            Nave->bMovimientoAutonomo = true; // volver a movimiento libre
        }
    }


