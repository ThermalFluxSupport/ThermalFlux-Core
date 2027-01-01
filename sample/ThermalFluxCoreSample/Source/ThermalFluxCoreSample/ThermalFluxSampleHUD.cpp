// Copyright ThermalFlux. All Rights Reserved.
#include "ThermalFluxSampleHUD.h"
#include "ThermalFluxSampleController.h"
#include "Engine/Canvas.h"
#include "EngineUtils.h"

void AThermalFluxSampleHUD::DrawHUD()
{
	Super::DrawHUD();
	if (!Canvas) { return; }

	if (!CachedController.IsValid() && GetWorld())
	{
		for (TActorIterator<AThermalFluxSampleController> It(GetWorld()); It; ++It)
		{
			CachedController = *It;
			break;
		}
	}

	// Crosshair at screen center for ApparentTempK probe
	const float CX = Canvas->SizeX * 0.5f;
	const float CY = Canvas->SizeY * 0.5f;
	DrawLine(CX - 10.0f, CY, CX + 10.0f, CY, FLinearColor(0.35f, 0.65f, 1.0f, 0.85f), 1.5f);
	DrawLine(CX, CY - 10.0f, CX, CY + 10.0f, FLinearColor(0.35f, 0.65f, 1.0f, 0.85f), 1.5f);

	DrawRect(FLinearColor(0.07f, 0.08f, 0.09f, 0.84f), 20.0f, 20.0f, 820.0f, 118.0f);
	DrawText(TEXT("ThermalFlux Core v2.9.0 - Sample Scene (L_ThermalFluxDemo)"), FLinearColor(0.89f, 0.58f, 0.23f), 34.0f, 30.0f, nullptr, 1.15f);

	if (CachedController.IsValid())
	{
		DrawText(CachedController->GetStatusSummary(), FLinearColor::White, 34.0f, 54.0f, nullptr, 1.0f);
	}
	DrawText(
		TEXT("[1]VIS [2]SWIR [3]MWIR [4]LWIR | [P]Palette | [M]Fixed/Auto Window | [G]Atm | [T]Solar+3h | [H/J]Heat/Cool | [R]Read Temp"),
		FLinearColor(0.98f, 0.75f, 0.14f), 34.0f, 112.0f, nullptr, 0.95f);
}
