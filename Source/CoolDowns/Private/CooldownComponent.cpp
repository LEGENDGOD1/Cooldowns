#include "CooldownComponent.h"
#include "Engine/World.h"

UCooldownComponent::UCooldownComponent()
{
	// Timestamp comparison needs no per-frame tick
	PrimaryComponentTick.bCanEverTick = false;
}

void UCooldownComponent::BeginPlay()
{
	Super::BeginPlay();
}

bool UCooldownComponent::IsAbilityOnCooldown(FName AbilityID) const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	const float* EndTimePtr = CooldownEndTimes.Find(AbilityID);
	if (!EndTimePtr)
	{
		return false;
	}

	return World->GetTimeSeconds() < *EndTimePtr;
}

void UCooldownComponent::StartAbilityCooldown(FName AbilityID, float CooldownDuration)
{
	if (CooldownDuration <= 0.0f)
	{
		return;
	}

	if (UWorld* World = GetWorld())
	{
		const float EndTime = World->GetTimeSeconds() + CooldownDuration;
		CooldownEndTimes.Add(AbilityID, EndTime);
	}
}

float UCooldownComponent::GetAbilityCooldownRemaining(FName AbilityID) const
{
	UWorld* World = GetWorld();
	const float* EndTimePtr = CooldownEndTimes.Find(AbilityID);

	if (!World || !EndTimePtr)
	{
		return 0.0f;
	}

	const float Remaining = *EndTimePtr - World->GetTimeSeconds();
	return FMath::Max(0.0f, Remaining);
}

void UCooldownComponent::ReduceAbilityCooldown(FName AbilityID, float TimeToReduce)
{
	if (TimeToReduce <= 0.0f)
	{
		return;
	}

	if (float* EndTimePtr = CooldownEndTimes.Find(AbilityID))
	{
		*EndTimePtr -= TimeToReduce;
	}
}

void UCooldownComponent::ClearAbilityCooldown(FName AbilityID)
{
	CooldownEndTimes.Remove(AbilityID);
}

bool UCooldownComponent::TryStartAbilityCooldown(FName AbilityID, float CooldownDuration)
{
	if (CooldownDuration <= 0.0f || IsAbilityOnCooldown(AbilityID))
	{
		return false;
	}

	StartAbilityCooldown(AbilityID, CooldownDuration);
	return true;
}