// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySlotWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "CooldownComponent.h"

void UAbilitySlotWidget::InitializeSlot(UCooldownComponent* InCooldownComp, FName AbilityID, float CooldownDuration, UTexture2D* InIcon)
{
	TrackedCooldownComp=InCooldownComp;

	TrackedAbilityID=AbilityID;

	TrackedCooldownDuration=FMath::Max(0.01f, CooldownDuration);
	
	if (AbilityIconImage && InIcon)
	{
		// Passing 'false' keeps the play-time widget 80x80 Size Box dimensions instead of resizing to the raw PNG resolution.
		AbilityIconImage->SetBrushFromTexture(InIcon, false);
	}
}

void UAbilitySlotWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (CooldownSweepImage)
	{
	CooldownMID = CooldownSweepImage->GetDynamicMaterial();
	CooldownSweepImage->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (CooldownText)
	{
	CooldownText->SetVisibility(ESlateVisibility::Collapsed);
	} 

}
void UAbilitySlotWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!TrackedCooldownComp)
	{
		return;
	}

	const float Remaining = TrackedCooldownComp->GetAbilityCooldownRemaining(TrackedAbilityID);

	if (Remaining > 0.0f)
	{
		if (CooldownSweepImage)
		{
			CooldownSweepImage->SetVisibility(ESlateVisibility::HitTestInvisible);

			if (CooldownMID)
			{
				CooldownMID->SetScalarParameterValue(FName("Progress"), Remaining / TrackedCooldownDuration);
			}
		}

		if (CooldownText)
		{
			CooldownText->SetVisibility(ESlateVisibility::HitTestInvisible);
			CooldownText->SetText(FText::AsNumber(FMath::CeilToInt(Remaining)));
		}
	}
	else
	{
		if (CooldownSweepImage)
		{
			CooldownSweepImage->SetVisibility(ESlateVisibility::Collapsed);
		}

		if (CooldownText)
		{
			CooldownText->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}