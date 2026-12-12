#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySlotWidget.generated.h"

// Tell the compiler these classes exist before we use pointers to them
class UImage;
class UTextBlock;
class UMaterialInstanceDynamic;
class UCooldownComponent;

UCLASS()
class COOLDOWNS_API UAbilitySlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// Called once to tell this widget WHICH CooldownComponent and WHICH ability name to watch
	UFUNCTION(BlueprintCallable, Category = "CooldownUI")
	void InitializeSlot(UCooldownComponent* InCooldownComp, FName InAbilityID, float InMaxCooldown);

protected:
	// C++ version of "Event Construct" — runs once when the widget spawns
	virtual void NativeConstruct() override;

	// C++ version of "Event Tick" — runs every frame to update the circular sweep and timer text
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// BindWidget automatically grabs the widgets with these EXACT names from your UMG Designer
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> AbilityIconImage;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> CooldownSweepImage;

	UPROPERTY(meta = (BindWidget))                      
	TObjectPtr<UTextBlock> CooldownText;

private:
	// Holds the player's CooldownComponent so we can ask for remaining time each frame
	UPROPERTY()
	TObjectPtr<UCooldownComponent> TrackedCooldownComp;

	// Holds the dynamic material instance so C++ can animate the circular radial sweep
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> CooldownMID;

	// The name of the ability we are tracking (e.g., "Ability1")
	FName TrackedAbilityID = NAME_None;

	// Total cooldown length (used to calculate the 0.0 to 1.0 radial sweep percentage)
	float MaxCooldownDuration = 5.0f;
};