// Copyright ThermalFlux. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ThermalFluxSampleGameMode.generated.h"

UCLASS()
class THERMALFLUXCORESAMPLE_API AThermalFluxSampleGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AThermalFluxSampleGameMode();
	virtual void BeginPlay() override;
};
