// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"
#include "EngineUtils.h"

// Sets default values
AEnemigo::AEnemigo()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));

	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}



}

// Called when the game starts or when spawned
void AEnemigo::BeginPlay()
{
	Super::BeginPlay();

    PosicionInicial = GetActorLocation();
    PuntosRuta.Empty();

    // Agregar punto inicial
    PuntosRuta.Add(PosicionInicial);

    // Generar 10 waypoints aleatorios (líneas rectas H/V/D)
    for (int32 i = 0; i < 10; i++)
    {
        float X = FMath::RandRange(WorldLimitesMin.X, WorldLimitesMax.X);
        float Y = FMath::RandRange(WorldLimitesMin.Y, WorldLimitesMax.Y);
        FVector NuevoPuntoRuta(X, Y, PosicionInicial.Z);  // Mantiene altura
        PuntosRuta.Add(NuevoPuntoRuta);
    }

    IndicePuntoRutaActual = 1;
}

// Called every frame
void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    FVector MovimientoBase = FVector::ZeroVector;

    if (!bMovimientoAutonomo)
    {
        FVector PosicionActual = GetActorLocation();
        
        float Distancia = FVector::Dist(PosicionActual, PosicionDestinoGameMode);

        if (Distancia <= Tolerancia)
        {
            // Waypoint alcanzado, siguiente
            return;
        }
        else
        {
            // Mover en línea recta
            FVector Direccion = (PosicionDestinoGameMode - PosicionActual).GetSafeNormal();
            FVector NuevaUbicacion = PosicionActual + (Direccion * VelocidadMovimiento * DeltaTime);
            SetActorLocation(NuevaUbicacion);
        }
    }
    else if (PuntosRuta.Num() > 1)
    {
        FVector UbicacionActual = GetActorLocation();
        FVector UbicacionDestino = PuntosRuta[IndicePuntoRutaActual];

        float Distancia = FVector::Dist(UbicacionActual, UbicacionDestino);

        if (Distancia <= Tolerancia)
        {
            // Waypoint alcanzado, siguiente
            IndicePuntoRutaActual++;
            if (IndicePuntoRutaActual >= PuntosRuta.Num())
            {
                // Volver al inicio
                IndicePuntoRutaActual = 0;
            }
        }
        else
        {
            // Mover en línea recta
            FVector Direccion = (UbicacionDestino - UbicacionActual).GetSafeNormal();
            FVector NuevaUbicacion = UbicacionActual + (Direccion * VelocidadMovimiento * DeltaTime);
            SetActorLocation(NuevaUbicacion);
        }
    }
    // --- Reglas de enjambre (Swarm/Boids) ---
    FVector Separacion = CalcularSeparacion();
    FVector Alineacion = CalcularAlineacion();
    FVector Cohesion = CalcularCohesion();

    FVector FuerzaSwarm = Separacion * 1.5f + Alineacion * 1.0f + Cohesion * 1.0f;

    // --- Movimiento combinado ---
    FVector NuevaUbicacion = GetActorLocation() + (MovimientoBase + FuerzaSwarm) * DeltaTime;
    SetActorLocation(NuevaUbicacion);
}
FVector AEnemigo::CalcularSeparacion()
{
    FVector Fuerza = FVector::ZeroVector;

    for (TActorIterator<AEnemigo> It(GetWorld()); It; ++It)
    {
        if (*It != this)
        {
            float Distancia = FVector::Dist(GetActorLocation(), It->GetActorLocation());
            if (Distancia < 200.0f) // radio de separación
            {
                Fuerza += (GetActorLocation() - It->GetActorLocation()).GetSafeNormal() / Distancia;
            }
        }
    }
    return Fuerza;
}

FVector AEnemigo::CalcularAlineacion()
{
    FVector DireccionPromedio = FVector::ZeroVector;
    int Conteo = 0;

    for (TActorIterator<AEnemigo> It(GetWorld()); It; ++It)
    {
        if (*It != this)
        {
            DireccionPromedio += It->VelocidadMovimiento * FVector(1, 0, 0); // ejemplo: dirección en X
            Conteo++;
        }
    }

    if (Conteo > 0)
        DireccionPromedio /= Conteo;

    return DireccionPromedio.GetSafeNormal();
}

FVector AEnemigo::CalcularCohesion()
{
    FVector Centro = FVector::ZeroVector;
    int Conteo = 0;

    for (TActorIterator<AEnemigo> It(GetWorld()); It; ++It)
    {
        if (*It != this)
        {
            Centro += It->GetActorLocation();
            Conteo++;
        }
    }

    if (Conteo > 0)
        Centro /= Conteo;

    return (Centro - GetActorLocation()).GetSafeNormal();
}
