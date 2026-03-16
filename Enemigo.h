// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemigo.generated.h"

class UStaticMeshComponent;

UENUM(BlueprintType)
enum class ETipoMovimiento : uint8
{
	Waypoints,
	Swarm,
	ZigZag,
	Circular,
	Aleatorio
};

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
ETipoMovimiento TipoMovimiento;

UCLASS()
class NAVESLAB01USFX_API AEnemigo : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemigo();

	UStaticMeshComponent* MallaEnemigo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
	float VelocidadMovimiento = 150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
	FVector WorldLimitesMin = FVector(-1000, -1000, 0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
	FVector WorldLimitesMax = FVector(1000, 1000, 0);

private:
	TArray<FVector> PuntosRuta;
	
	int32 IndicePuntoRutaActual = 0;

	FVector PosicionInicial;
	
	float Tolerancia = 50.0f;

	float TiempoAcumulado = 0.0f;

	// --- Funciones de enjambre ---
	FVector CalcularSeparacion();
	FVector CalcularAlineacion();
	FVector CalcularCohesion();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
	bool bMovimientoAutonomo = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
	FVector PosicionDestinoGameMode;



protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
