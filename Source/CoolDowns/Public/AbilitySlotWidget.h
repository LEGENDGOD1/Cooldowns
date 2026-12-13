// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySlotWidget.generated.h"

class UImage;
class UTextBlock;
class UMaterialInstanceDynamic;
class UCooldownComponent;

UCLASS()
class COOLDOWNS_API UAbilitySlotWidget : public UUserWidget
{
	GENERATED_BODY()
	

public: 
	UFUNCTION(BlueprintCallable, Category = "AbilitySlot")
	void InitializeSlot(UCooldownComponent* InCooldownComp, FName AbilityID, float CooldownDuration);

private:
	UPROPERTY()
	TObjectPtr<UCooldownComponent>TrackedCooldownComp;

	UPROPERTY()
	FName TrackedAbilityID;

	UPROPERTY()
	float TrackedCooldownDuration;

	UPROPERTY()		
	TObjectPtr<UMaterialInstanceDynamic>CooldownMID;

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> AbilityIconImage;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> CooldownSweepImage;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CooldownText;

	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
