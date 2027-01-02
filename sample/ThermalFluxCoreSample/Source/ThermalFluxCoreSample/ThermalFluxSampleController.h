// Copyright ThermalFlux. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ThermalInterfaces.h"
#include "ThermalFluxSampleController.generated.h"

class ACameraActor;
class ADirectionalLight;
class AExponentialHeightFog;
class ASkyLight;
class UThermalAtmosphereAsset;
class UThermalCameraComponent;
class UThermalEmitterComponent;
class UThermalSensorPresetAsset;

/**
 * Interactive Blueprintable controller demonstrating ThermalFlux Core v2.9.0:
 * - 350 K 4-Material Kirchhoff Rack (Blackbody / Asphalt / Painted Metal / Bare Aluminum)
 * - Dynamic heatable cylinder target (runtime SetCurrentTemperatureK)
 * - 180 / 520 / 1120 m distant warm reference towers for 5 km .tflut atmosphere testing
 * - Full BlueprintCallable controls for bands, palettes, fixed AGC windows, climate, and readout.
 */
UCLASS(Blueprintable)
class THERMALFLUXCORESAMPLE_API AThermalFluxSampleController : public AActor
{
	GENERATED_BODY()

public:
	AThermalFluxSampleController();

	UFUNCTION(BlueprintCallable, Category = "ThermalFlux|Sample")
	void SetSpectralBand(EThermalBandPreset NewBand);

	UFUNCTION(BlueprintCallable, Category = "ThermalFlux|Sample")
	void CyclePaletteMode();

	UFUNCTION(BlueprintCallable, Category = "ThermalFlux|Sample")
	void ToggleFixedTemperatureWindow();

	UFUNCTION(BlueprintCallable, Category = "ThermalFlux|Sample")
	void CycleAtmospherePreset();

	UFUNCTION(BlueprintCallable, Category = "ThermalFlux|Sample")
	void SetSolarHourAndSun(float NewSolarHour);

	UFUNCTION(BlueprintCallable, Category = "ThermalFlux|Sample")
	void SetDynamicTargetTemperatureK(float NewTempK);

	UFUNCTION(BlueprintCallable, Category = "ThermalFlux|Sample")
	int32 RunAutoMapSceneMaterials();

	UFUNCTION(BlueprintCallable, Category = "ThermalFlux|Sample")
	void RequestCenterApparentTemp();

	UFUNCTION(BlueprintPure, Category = "ThermalFlux|Sample")
	float GetLatestApparentTempK() const { return LatestApparentTempK; }

	UFUNCTION(BlueprintPure, Category = "ThermalFlux|Sample")
	FString GetStatusSummary() const;

	UPROPERTY(BlueprintReadOnly, Category = "ThermalFlux|Sample")
	bool bThermalOverlayEnabled = true;

	UPROPERTY(BlueprintReadOnly, Category = "ThermalFlux|Sample")
	bool bUseFixedWindow = true;

	UPROPERTY(BlueprintReadOnly, Category = "ThermalFlux|Sample")
	float DynamicTargetTempK = 360.0f;

	UPROPERTY(BlueprintReadOnly, Category = "ThermalFlux|Sample")
	float CurrentSolarHour = 13.5f;

	UPROPERTY(BlueprintReadOnly, Category = "ThermalFlux|Sample")
	int32 CurrentAtmIndex = 0;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	void BuildSampleWorld();
	void UpdateSunTransform();
	void BindHotkeys();

	void OnBandVIS();
	void OnBandSWIR();
	void OnBandMWIR();
	void OnBandLWIR();
	void OnStepDiurnal();
	void OnHeatTarget();
	void OnCoolTarget();

	UPROPERTY(Transient)
	TObjectPtr<ACameraActor> ViewCamera = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UThermalCameraComponent> ThermalCam = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UThermalSensorPresetAsset> SensorPreset = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UThermalEmitterComponent> DynamicTargetEmitter = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<ADirectionalLight> SunLight = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<ASkyLight> SkyLightActor = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<AExponentialHeightFog> HeightFogActor = nullptr;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UThermalAtmosphereAsset>> AtmospherePresets;

	TArray<FString> AtmosphereLabels;
	float LatestApparentTempK = 0.0f;
	bool bHasValidProbe = false;
	bool bUseSwirFixedWindow = false;
	FString LastAutoMapSummary;
};
