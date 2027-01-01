// Copyright ThermalFlux. All Rights Reserved.
#include "ThermalFluxSampleGameMode.h"
#include "ThermalFluxSampleController.h"
#include "ThermalFluxSampleHUD.h"
#include "Engine/World.h"
#include "EngineUtils.h"

AThermalFluxSampleGameMode::AThermalFluxSampleGameMode()
{
	HUDClass = AThermalFluxSampleHUD::StaticClass();
}

void AThermalFluxSampleGameMode::BeginPlay()
{
	Super::BeginPlay();
	if (UWorld* World = GetWorld())
	{
		for (TActorIterator<AThermalFluxSampleController> It(World); It; ++It)
		{
			return;
		}
		FActorSpawnParameters SP;
		SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		World->SpawnActor<AThermalFluxSampleController>(FVector::ZeroVector, FRotator::ZeroRotator, SP);
	}
}
