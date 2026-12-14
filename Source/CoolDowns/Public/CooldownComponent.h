#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CooldownComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COOLDOWNS_API UCooldownComponent : public UActorComponent {
	GENERATED_BODY()

public:
	UCooldownComponent();

	UPROPERTY()
	TMap<FName, float> CooldownEndTimes;

	UFUNCTION(BlueprintPure, Category = "Cooldown")
	bool IsAbilityOnCooldown(FName AbilityID) const;

	UFUNCTION(BlueprintCallable, Category = "Cooldown")
	void StartAbilityCooldown(FName AbilityID, float CooldownDuration);

	UFUNCTION(BlueprintPure, Category = "Cooldown")
	float GetAbilityCooldownRemaining(FName AbilityID) const;

	UFUNCTION(BlueprintCallable, Category = "Cooldown")
	void ReduceAbilityCooldown(FName AbilityID, float TimeToReduce);

	UFUNCTION(BlueprintCallable, Category = "Cooldown")
	void ClearAbilityCooldown(FName AbilityID);

	UFUNCTION(BlueprintCallable, Category = "Cooldown")
	bool TryStartAbilityCooldown(FName AbilityID, float CooldownDuration);

protected:
	virtual void BeginPlay() override;
};