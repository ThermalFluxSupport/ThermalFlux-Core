// Copyright ThermalFlux. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ThermalFluxSampleHUD.generated.h"

class AThermalFluxSampleController;

UCLASS()
class THERMALFLUXCORESAMPLE_API AThermalFluxSampleHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

private:
	TWeakObjectPtr<AThermalFluxSampleController> CachedController;
};
