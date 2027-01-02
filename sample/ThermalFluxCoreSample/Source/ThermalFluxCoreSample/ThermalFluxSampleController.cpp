// Copyright ThermalFlux. All Rights Reserved.
#include "ThermalFluxSampleController.h"
#include "ThermalAssets.h"
#include "ThermalCameraComponent.h"
#include "ThermalEmitterComponent.h"
#include "ThermalFluxRenderingModule.h"
#include "ThermalPixelProbe.h"
#include "ThermalWorldSubsystem.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/InputComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/SkyLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "InputCoreTypes.h"
#include "Modules/ModuleManager.h"

namespace
{
	AStaticMeshActor* SpawnSampleMesh(
		UWorld* World,
		UStaticMesh* Mesh,
		const FVector& Loc,
		const FRotator& Rot,
		const FVector& Scale,
		UThermalMaterialAsset* ThermalMat,
		float TempK,
		bool bUseDiurnal,
		const TCHAR* Label,
		UThermalEmitterComponent** OutEmitter = nullptr)
	{
		if (!World || !Mesh) { return nullptr; }
		FActorSpawnParameters SP;
		SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		AStaticMeshActor* Actor = World->SpawnActor<AStaticMeshActor>(Loc, Rot, SP);
		if (!Actor) { return nullptr; }
		UStaticMeshComponent* SMC = Actor->GetStaticMeshComponent();
		SMC->SetMobility(EComponentMobility::Movable);
		SMC->SetStaticMesh(Mesh);
		Actor->SetActorScale3D(Scale);
		if (ThermalMat)
		{
			SMC->SetRenderCustomDepth(true);
			UThermalEmitterComponent* Em = NewObject<UThermalEmitterComponent>(Actor, Label);
			Actor->AddInstanceComponent(Em);
			Em->MaterialAsset = ThermalMat;
			Em->InitialTemperatureK = TempK;
			Em->bUseDiurnalEquilibriumTemp = bUseDiurnal;
			Em->RegisterComponent();
			Em->SetCurrentTemperatureK(TempK);
			if (OutEmitter) { *OutEmitter = Em; }
		}
		return Actor;
	}

	const TCHAR* BandLabel(EThermalBandPreset Band)
	{
		switch (Band)
		{
		case EThermalBandPreset::VIS:  return TEXT("VIS (0.38-0.78 um)");
		case EThermalBandPreset::SWIR: return TEXT("SWIR (1.0-1.7 um)");
		case EThermalBandPreset::MWIR: return TEXT("MWIR (3.0-5.0 um)");
		case EThermalBandPreset::LWIR: return TEXT("LWIR (8.0-14.0 um)");
		default:                       return TEXT("Custom");
		}
	}

	const TCHAR* PaletteLabel(EThermalPaletteMode Mode)
	{
		switch (Mode)
		{
		case EThermalPaletteMode::WhiteHot: return TEXT("WhiteHot (Default)");
		case EThermalPaletteMode::Ironbow:  return TEXT("Ironbow");
		case EThermalPaletteMode::BlackHot: return TEXT("BlackHot");
		case EThermalPaletteMode::Rainbow:  return TEXT("Rainbow");
		case EThermalPaletteMode::Arctic:   return TEXT("Arctic");
		default:                            return TEXT("Unknown");
		}
	}
}

AThermalFluxSampleController::AThermalFluxSampleController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AThermalFluxSampleController::BeginPlay()
{
	Super::BeginPlay();
	if (IConsoleVariable* DepthCvar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.CustomDepth")))
	{
		DepthCvar->Set(3, ECVF_SetByCode);
	}
	BuildSampleWorld();
	BindHotkeys();
	RequestCenterApparentTemp();
}

void AThermalFluxSampleController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (FThermalFluxRenderingModule* Mod = FModuleManager::GetModulePtr<FThermalFluxRenderingModule>(TEXT("ThermalFluxRendering")))
	{
		if (TSharedPtr<FThermalPixelProbeManager, ESPMode::ThreadSafe> Probe = Mod->GetPixelProbeManager())
		{
			const FThermalProbeResult Res = Probe->GetLatestResult();
			if (Res.bValid)
			{
				LatestApparentTempK = Res.ApparentTempK;
				bHasValidProbe = true;
			}
		}
	}
}

void AThermalFluxSampleController::BuildSampleWorld()
{
	UWorld* World = GetWorld();
	if (!World) { return; }

	FActorSpawnParameters SP;
	SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Load all 5 shipped Core atmosphere presets
	const TCHAR* AtmPaths[5] = {
		TEXT("/ThermalFlux/Atmosphere/DA_Atm_Clear.DA_Atm_Clear"),
		TEXT("/ThermalFlux/Atmosphere/DA_Atm_RadiationFog.DA_Atm_RadiationFog"),
		TEXT("/ThermalFlux/Atmosphere/DA_Atm_Rain.DA_Atm_Rain"),
		TEXT("/ThermalFlux/Atmosphere/DA_Atm_Tropical.DA_Atm_Tropical"),
		TEXT("/ThermalFlux/Atmosphere/DA_Atm_SubArcticWinter.DA_Atm_SubArcticWinter"),
	};
	const TCHAR* AtmNames[5] = {
		TEXT("DA_Atm_Clear"),
		TEXT("DA_Atm_RadiationFog"),
		TEXT("DA_Atm_Rain"),
		TEXT("DA_Atm_Tropical"),
		TEXT("DA_Atm_SubArcticWinter"),
	};
	AtmospherePresets.Reset();
	AtmosphereLabels.Reset();
	for (int32 i = 0; i < 5; ++i)
	{
		if (UThermalAtmosphereAsset* A = LoadObject<UThermalAtmosphereAsset>(nullptr, AtmPaths[i]))
		{
			AtmospherePresets.Add(A);
			AtmosphereLabels.Add(AtmNames[i]);
		}
	}

	// Prefer pre-placed actors from L_ThermalFluxDemo.umap when present.
	for (TActorIterator<ADirectionalLight> It(World); It; ++It) { SunLight = *It; break; }
	for (TActorIterator<ASkyLight> It(World); It; ++It) { SkyLightActor = *It; break; }
	for (TActorIterator<AExponentialHeightFog> It(World); It; ++It) { HeightFogActor = *It; break; }
	for (TActorIterator<ACameraActor> It(World); It; ++It)
	{
		if (UThermalCameraComponent* FoundCam = It->FindComponentByClass<UThermalCameraComponent>())
		{
			ViewCamera = *It;
			ThermalCam = FoundCam;
			SensorPreset = FoundCam->SensorPreset;
			break;
		}
	}
	for (TActorIterator<AStaticMeshActor> It(World); It; ++It)
	{
		if (UThermalEmitterComponent* Em = It->FindComponentByClass<UThermalEmitterComponent>())
		{
			if (It->GetName().Contains(TEXT("DynamicTarget"))
#if WITH_EDITOR
				|| It->GetActorLabel().Contains(TEXT("DynamicTarget"))
#endif
				)
			{
				DynamicTargetEmitter = Em;
				DynamicTargetTempK = Em->InitialTemperatureK;
				break;
			}
		}
	}

	const bool bHasPlacedScene = (ViewCamera != nullptr && ThermalCam != nullptr && SunLight != nullptr);
	if (bHasPlacedScene)
	{
		if (!SensorPreset)
		{
			SensorPreset = NewObject<UThermalSensorPresetAsset>(this);
			SensorPreset->BandPreset = EThermalBandPreset::LWIR;
			SensorPreset->ApplyBandPresetDefaults();
			SensorPreset->PaletteMode = EThermalPaletteMode::WhiteHot;
			SensorPreset->DisplayAgcMode = EThermalAgcMode::ManualWindow;
			SensorPreset->DisplayMinTempC = 0.0f;
			SensorPreset->DisplayMaxTempC = 62.0f;
			SensorPreset->SanitizeParameters();
			ThermalCam->SensorPreset = SensorPreset;
		}
		if (UThermalWorldSubsystem* Sub = World->GetSubsystem<UThermalWorldSubsystem>())
		{
			if (AtmospherePresets.Num() > 0 && !Sub->GlobalAtmosphere) { Sub->GlobalAtmosphere = AtmospherePresets[0]; }
			Sub->bUseClimatologyAutoEnvironment = true;
			Sub->SiteLatitudeDeg = 39.9042;
			Sub->SiteLongitudeDeg = 116.4074;
			Sub->SolarHour = CurrentSolarHour;
			Sub->ApplyClimatologyFromGeoCoords();
		}
		UpdateSunTransform();
		if (APlayerController* PC = World->GetFirstPlayerController())
		{
			PC->SetViewTarget(ViewCamera);
		}
		return;
	}

	// Fallback procedural scene when running on an empty map.
	SunLight = World->SpawnActor<ADirectionalLight>(FVector(0, 0, 2000), FRotator(-51.0f, -10.0f, 0.0f), SP);
	if (SunLight)
	{
		UDirectionalLightComponent* DLC = Cast<UDirectionalLightComponent>(SunLight->GetLightComponent());
		DLC->SetMobility(EComponentMobility::Movable);
		DLC->SetIntensity(8.0f);
		DLC->SetAtmosphereSunLight(true);
	}
	AActor* SkyAtmActor = World->SpawnActor<AActor>(FVector::ZeroVector, FRotator::ZeroRotator, SP);
	if (SkyAtmActor)
	{
		USkyAtmosphereComponent* SkyAtm = NewObject<USkyAtmosphereComponent>(SkyAtmActor, TEXT("SkyAtmosphere"));
		SkyAtmActor->SetRootComponent(SkyAtm);
		SkyAtm->RegisterComponent();
	}
	SkyLightActor = World->SpawnActor<ASkyLight>(FVector(0, 0, 1200), FRotator::ZeroRotator, SP);
	if (SkyLightActor && SkyLightActor->GetLightComponent())
	{
		SkyLightActor->GetLightComponent()->SetMobility(EComponentMobility::Movable);
		SkyLightActor->GetLightComponent()->RecaptureSky();
	}
	HeightFogActor = World->SpawnActor<AExponentialHeightFog>(FVector::ZeroVector, FRotator::ZeroRotator, SP);
	if (HeightFogActor && HeightFogActor->GetComponent())
	{
		HeightFogActor->GetComponent()->SetFogDensity(0.0015f);
		HeightFogActor->GetComponent()->SetFogHeightFalloff(0.05f);
	}

	// Ground & calibration meshes
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* Cyl = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	UThermalMaterialAsset* MBlack = LoadObject<UThermalMaterialAsset>(nullptr, TEXT("/ThermalFlux/Materials/DA_Mat_Blackbody.DA_Mat_Blackbody"));
	UThermalMaterialAsset* MAsphalt = LoadObject<UThermalMaterialAsset>(nullptr, TEXT("/ThermalFlux/Materials/DA_Mat_Asphalt.DA_Mat_Asphalt"));
	UThermalMaterialAsset* MPainted = LoadObject<UThermalMaterialAsset>(nullptr, TEXT("/ThermalFlux/Materials/DA_Mat_PaintedMetal.DA_Mat_PaintedMetal"));
	UThermalMaterialAsset* MAlum = LoadObject<UThermalMaterialAsset>(nullptr, TEXT("/ThermalFlux/Materials/DA_Mat_Aluminum.DA_Mat_Aluminum"));

	// Wide ground plane (L1 automatic fallback)
	SpawnSampleMesh(World, Cube, FVector(60000.0, 0.0, -50.0), FRotator::ZeroRotator, FVector(1600.0, 600.0, 1.0), nullptr, 295.0f, true, TEXT("Ground"));

	// 350 K Same-Temp 4-Material Kirchhoff Rack (tilted skyward to contrast eps vs cold-sky reflection)
	const FRotator RackRot(-22.0f, 0.0f, 0.0f);
	const FVector RackScale(0.20f, 1.25f, 1.90f);
	SpawnSampleMesh(World, Cube, FVector(900.0, -240.0, 140.0), RackRot, RackScale, MBlack,   350.0f, false, TEXT("Kirchhoff_Blackbody350K"));
	SpawnSampleMesh(World, Cube, FVector(900.0,  -80.0, 140.0), RackRot, RackScale, MAsphalt, 350.0f, false, TEXT("Kirchhoff_Asphalt350K"));
	SpawnSampleMesh(World, Cube, FVector(900.0,   80.0, 140.0), RackRot, RackScale, MPainted, 350.0f, false, TEXT("Kirchhoff_Painted350K"));
	SpawnSampleMesh(World, Cube, FVector(900.0,  240.0, 140.0), RackRot, RackScale, MAlum,    350.0f, false, TEXT("Kirchhoff_Aluminum350K"));

	// Runtime heatable/coolable cylinder (demonstrates SetCurrentTemperatureK in C++ and Blueprint)
	UThermalEmitterComponent* DynEm = nullptr;
	SpawnSampleMesh(World, Cyl, FVector(900.0, 420.0, 110.0), FRotator::ZeroRotator, FVector(1.0f, 1.0f, 2.2f), MBlack, DynamicTargetTempK, false, TEXT("DynamicTarget"), &DynEm);
	DynamicTargetEmitter = DynEm;

	// Long-range 350 K reference towers at ~180 m, ~520 m, ~1120 m (5 km .tflut atmosphere proof)
	SpawnSampleMesh(World, Cube, FVector(18000.0,  -600.0, 1000.0), FRotator::ZeroRotator, FVector(5.0, 5.0, 20.0),  MBlack, 350.0f, false, TEXT("Tower_180m"));
	SpawnSampleMesh(World, Cube, FVector(52000.0,   500.0, 1500.0), FRotator::ZeroRotator, FVector(12.0, 12.0, 30.0), MBlack, 350.0f, false, TEXT("Tower_520m"));
	SpawnSampleMesh(World, Cube, FVector(112000.0, 2200.0, 2400.0), FRotator::ZeroRotator, FVector(24.0, 24.0, 48.0), MBlack, 350.0f, false, TEXT("Tower_1120m"));

	// Main PIE camera with ThermalCameraComponent (WhiteHot LWIR 0-62 C fixed window)
	SensorPreset = NewObject<UThermalSensorPresetAsset>(this);
	SensorPreset->BandPreset = EThermalBandPreset::LWIR;
	SensorPreset->ApplyBandPresetDefaults();
	SensorPreset->GainMode = EThermalSensorGainMode::Mid_Neg20To650C;
	SensorPreset->ApplyGainModeDefaults();
	SensorPreset->PaletteMode = EThermalPaletteMode::WhiteHot;
	SensorPreset->DisplayAgcMode = EThermalAgcMode::ManualWindow;
	SensorPreset->DisplayMinTempC = 0.0f;
	SensorPreset->DisplayMaxTempC = 62.0f;
	SensorPreset->SanitizeParameters();

	const FVector CamPos(-200.0, 40.0, 260.0);
	const FRotator CamRot = (FVector(900.0, 60.0, 140.0) - CamPos).Rotation();
	ViewCamera = World->SpawnActor<ACameraActor>(CamPos, CamRot, SP);
	if (ViewCamera)
	{
		ThermalCam = NewObject<UThermalCameraComponent>(ViewCamera, TEXT("SampleThermalCam"));
		ViewCamera->AddInstanceComponent(ThermalCam);
		ThermalCam->AttachToComponent(ViewCamera->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
		ThermalCam->SensorPreset = SensorPreset;
		ThermalCam->bThermalActive = true;
		ThermalCam->RegisterComponent();

		if (APlayerController* PC = World->GetFirstPlayerController())
		{
			PC->SetViewTarget(ViewCamera);
		}
	}
}

void AThermalFluxSampleController::BindHotkeys()
{
	APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
	if (!PC) { return; }
	EnableInput(PC);
	if (!InputComponent) { return; }
	InputComponent->BindKey(EKeys::One,   IE_Pressed, this, &AThermalFluxSampleController::OnBandVIS);
	InputComponent->BindKey(EKeys::Two,   IE_Pressed, this, &AThermalFluxSampleController::OnBandSWIR);
	InputComponent->BindKey(EKeys::Three, IE_Pressed, this, &AThermalFluxSampleController::OnBandMWIR);
	InputComponent->BindKey(EKeys::Four,  IE_Pressed, this, &AThermalFluxSampleController::OnBandLWIR);
	InputComponent->BindKey(EKeys::P,     IE_Pressed, this, &AThermalFluxSampleController::CyclePaletteMode);
	InputComponent->BindKey(EKeys::M,     IE_Pressed, this, &AThermalFluxSampleController::ToggleFixedTemperatureWindow);
	InputComponent->BindKey(EKeys::G,     IE_Pressed, this, &AThermalFluxSampleController::CycleAtmospherePreset);
	InputComponent->BindKey(EKeys::T,     IE_Pressed, this, &AThermalFluxSampleController::OnStepDiurnal);
	InputComponent->BindKey(EKeys::H,     IE_Pressed, this, &AThermalFluxSampleController::OnHeatTarget);
	InputComponent->BindKey(EKeys::J,     IE_Pressed, this, &AThermalFluxSampleController::OnCoolTarget);
	InputComponent->BindKey(EKeys::R,     IE_Pressed, this, &AThermalFluxSampleController::RequestCenterApparentTemp);
}

void AThermalFluxSampleController::OnBandVIS()  { SetSpectralBand(EThermalBandPreset::VIS); }
void AThermalFluxSampleController::OnBandSWIR() { SetSpectralBand(EThermalBandPreset::SWIR); }
void AThermalFluxSampleController::OnBandMWIR() { SetSpectralBand(EThermalBandPreset::MWIR); }
void AThermalFluxSampleController::OnBandLWIR() { SetSpectralBand(EThermalBandPreset::LWIR); }
void AThermalFluxSampleController::OnStepDiurnal() { SetSolarHourAndSun(FMath::Fmod(CurrentSolarHour + 3.0f, 24.0f)); }
void AThermalFluxSampleController::OnHeatTarget()  { SetDynamicTargetTemperatureK(DynamicTargetTempK + 20.0f); }
void AThermalFluxSampleController::OnCoolTarget()  { SetDynamicTargetTemperatureK(DynamicTargetTempK - 20.0f); }

void AThermalFluxSampleController::SetSpectralBand(EThermalBandPreset NewBand)
{
	if (!SensorPreset || !ThermalCam) { return; }
	if (NewBand == EThermalBandPreset::VIS)
	{
		bThermalOverlayEnabled = false;
		ThermalCam->bThermalActive = false;
		return;
	}
	bThermalOverlayEnabled = true;
	ThermalCam->bThermalActive = true;
	SensorPreset->BandPreset = NewBand;
	SensorPreset->ApplyBandPresetDefaults();
	if (NewBand == EThermalBandPreset::SWIR)
	{
		// With OH Meinel nightglow + shortwave artificial lights modeled in ThermalRadiancePassCS,
		// SWIR defaults independently to AutoPercentile while preserving MWIR/LWIR's bUseFixedWindow.
		SensorPreset->DisplayAgcMode = bUseSwirFixedWindow
			? EThermalAgcMode::ManualWindow
			: EThermalAgcMode::AutoPercentile;
		if (bUseSwirFixedWindow)
		{
			SensorPreset->DisplayMinTempC = 150.0f;
			SensorPreset->DisplayMaxTempC = 380.0f;
		}
	}
	else
	{
		SensorPreset->DisplayAgcMode = bUseFixedWindow
			? EThermalAgcMode::ManualWindow
			: EThermalAgcMode::AutoPercentile;
		if (bUseFixedWindow)
		{
			SensorPreset->DisplayMinTempC = 0.0f;
			SensorPreset->DisplayMaxTempC = 62.0f;
		}
	}
	SensorPreset->SanitizeParameters();
	RequestCenterApparentTemp();
}

void AThermalFluxSampleController::CyclePaletteMode()
{
	if (!SensorPreset) { return; }
	const uint8 Next = (static_cast<uint8>(SensorPreset->PaletteMode) + 1u) % 5u;
	SensorPreset->PaletteMode = static_cast<EThermalPaletteMode>(Next);
}

void AThermalFluxSampleController::ToggleFixedTemperatureWindow()
{
	if (!SensorPreset) { return; }
	if (SensorPreset->BandPreset == EThermalBandPreset::SWIR)
	{
		bUseSwirFixedWindow = !bUseSwirFixedWindow;
		SensorPreset->DisplayAgcMode = bUseSwirFixedWindow
			? EThermalAgcMode::ManualWindow
			: EThermalAgcMode::AutoPercentile;
		if (bUseSwirFixedWindow)
		{
			SensorPreset->DisplayMinTempC = 150.0f;
			SensorPreset->DisplayMaxTempC = 380.0f;
		}
	}
	else
	{
		bUseFixedWindow = !bUseFixedWindow;
		SensorPreset->DisplayAgcMode = bUseFixedWindow
			? EThermalAgcMode::ManualWindow
			: EThermalAgcMode::AutoPercentile;
		if (bUseFixedWindow)
		{
			SensorPreset->DisplayMinTempC = 0.0f;
			SensorPreset->DisplayMaxTempC = 62.0f;
		}
	}
	SensorPreset->SanitizeParameters();
}

void AThermalFluxSampleController::CycleAtmospherePreset()
{
	if (AtmospherePresets.Num() == 0) { return; }
	CurrentAtmIndex = (CurrentAtmIndex + 1) % AtmospherePresets.Num();
	if (UWorld* World = GetWorld())
	{
		if (UThermalWorldSubsystem* Sub = World->GetSubsystem<UThermalWorldSubsystem>())
		{
			Sub->GlobalAtmosphere = AtmospherePresets[CurrentAtmIndex];
		}
	}
	if (HeightFogActor && HeightFogActor->GetComponent())
	{
		const bool bIsFog = AtmosphereLabels.IsValidIndex(CurrentAtmIndex) && AtmosphereLabels[CurrentAtmIndex].Contains(TEXT("Fog"));
		HeightFogActor->GetComponent()->SetFogDensity(bIsFog ? 0.014f : 0.0015f);
		HeightFogActor->GetComponent()->SetFogHeightFalloff(bIsFog ? 0.005f : 0.05f);
	}
	RequestCenterApparentTemp();
}

void AThermalFluxSampleController::SetSolarHourAndSun(float NewSolarHour)
{
	CurrentSolarHour = FMath::Fmod(FMath::Max(0.0f, NewSolarHour), 24.0f);
	if (UWorld* World = GetWorld())
	{
		if (UThermalWorldSubsystem* Sub = World->GetSubsystem<UThermalWorldSubsystem>())
		{
			if (Sub->bUseClimatologyAutoEnvironment)
			{
				Sub->SolarHour = CurrentSolarHour;
				Sub->ApplyClimatologyFromGeoCoords();
			}
		}
	}
	UpdateSunTransform();
	RequestCenterApparentTemp();
}

void AThermalFluxSampleController::UpdateSunTransform()
{
	UThermalWorldSubsystem* Sub = GetWorld() ? GetWorld()->GetSubsystem<UThermalWorldSubsystem>() : nullptr;
	const float RawElevDeg = 54.0f * FMath::Sin((CurrentSolarHour - 6.0f) / 12.0f * PI);
	const float ClampedElev = FMath::Max(1.0f, RawElevDeg);
	const float AzDeg = -150.0f + 140.0f * FMath::Clamp((CurrentSolarHour - 4.0f) / 18.0f, 0.0f, 1.0f);
	const float SunVis = FMath::Clamp((RawElevDeg + 2.0f) / 14.0f, 0.0f, 1.0f);
	if (SunLight)
	{
		SunLight->SetActorRotation(FRotator(-ClampedElev, AzDeg, 0.0f));
		if (UDirectionalLightComponent* DLC = Cast<UDirectionalLightComponent>(SunLight->GetLightComponent()))
		{
			DLC->SetIntensity(8.0f * SunVis);
		}
	}
	if (Sub)
	{
		Sub->SolarHour = CurrentSolarHour;
		if (SunLight)
		{
			Sub->SunDirection = (RawElevDeg > 0.5f)
				? -SunLight->GetActorForwardVector().GetSafeNormal()
				: FVector(0.0, 0.0, -0.2);
		}
	}
}

void AThermalFluxSampleController::SetDynamicTargetTemperatureK(float NewTempK)
{
	DynamicTargetTempK = FMath::Clamp(NewTempK, 200.0f, 1200.0f);
	if (DynamicTargetEmitter)
	{
		DynamicTargetEmitter->SetCurrentTemperatureK(DynamicTargetTempK);
	}
}

int32 AThermalFluxSampleController::RunAutoMapSceneMaterials()
{
	if (UThermalWorldSubsystem* Sub = GetWorld() ? GetWorld()->GetSubsystem<UThermalWorldSubsystem>() : nullptr)
	{
		return Sub->AutoMapSceneMaterials(LastAutoMapSummary);
	}
	return 0;
}

void AThermalFluxSampleController::RequestCenterApparentTemp()
{
	if (FThermalFluxRenderingModule* Mod = FModuleManager::GetModulePtr<FThermalFluxRenderingModule>(TEXT("ThermalFluxRendering")))
	{
		if (TSharedPtr<FThermalPixelProbeManager, ESPMode::ThreadSafe> Probe = Mod->GetPixelProbeManager())
		{
			Probe->RequestProbe(FVector2f(0.5f, 0.5f), false);
		}
	}
}

FString AThermalFluxSampleController::GetStatusSummary() const
{
	const TCHAR* BandStr = bThermalOverlayEnabled && SensorPreset ? BandLabel(SensorPreset->BandPreset) : TEXT("VIS (RGB Passthrough)");
	const TCHAR* PalStr = SensorPreset ? PaletteLabel(SensorPreset->PaletteMode) : TEXT("N/A");
	const FString AtmStr = AtmosphereLabels.IsValidIndex(CurrentAtmIndex) ? AtmosphereLabels[CurrentAtmIndex] : TEXT("None");
	const FString AgcStr = (SensorPreset && SensorPreset->DisplayAgcMode == EThermalAgcMode::ManualWindow)
		? FString::Printf(TEXT("ManualWindow (%.0f-%.0f C)"), SensorPreset->DisplayMinTempC, SensorPreset->DisplayMaxTempC)
		: TEXT("AutoPercentile");
	const FString ProbeStr = bHasValidProbe
		? FString::Printf(TEXT("%.2f K (%.2f C)"), LatestApparentTempK, LatestApparentTempK - 273.15f)
		: TEXT("Press [R]");

	return FString::Printf(
		TEXT("Band: %s  |  Palette: %s  |  AGC: %s\nAtmosphere: %s  |  SolarHour: %.1f  |  DynamicTarget: %.1f K (%.1f C)\nCenter ApparentTemp: %s"),
		BandStr, PalStr, *AgcStr, *AtmStr, CurrentSolarHour,
		DynamicTargetTempK, DynamicTargetTempK - 273.15f, *ProbeStr);
}
