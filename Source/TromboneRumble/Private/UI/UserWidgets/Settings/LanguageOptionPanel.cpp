// Copyright (C) 2026 biksari studio. All Rights Reserved.

#include "UI/UserWidgets/Settings/LanguageOptionPanel.h"
#include "Kismet/KismetInternationalizationLibrary.h"
#include "UI/UserWidgets/Settings/SubWidgets/OptionCycleRowWidget.h"

UWidget* ULanguageOptionPanel::GetFirstFocusRow() const
{
	return OC_Language ? OC_Language->GetFocusWidget() : nullptr;
}

void ULanguageOptionPanel::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	SavedCulture = UKismetInternationalizationLibrary::GetCurrentLanguage();
	
	if (OC_Language)
	{
		OC_Language->OnRotatedWithDirection().AddDynamic(this, &ThisClass::OnLanguageRotated);
	}
}

void ULanguageOptionPanel::RefreshUI()
{
	Super::RefreshUI();
	
	int32 TargetIndex = 0;
	const FString CurrentCulture = UKismetInternationalizationLibrary::GetCurrentLanguage();
	for (int32 i = 0; i < SupportedCultures.Num(); ++i)
	{
		if (SupportedCultures[i].Equals(CurrentCulture))
		{
			TargetIndex = i;
			break;
		}
	}
	
	if (OC_Language)
	{
		OC_Language->SetSelectedIndex(TargetIndex);
	}
}

void ULanguageOptionPanel::ApplySettingsFromUI(bool bSaveToDisk)
{
	Super::ApplySettingsFromUI(bSaveToDisk);
	
	const int32 SelectedIndex = OC_Language->GetCurrentIndex();
	
	if (SupportedCultures.IsValidIndex(SelectedIndex))
	{
		const FString NewCulture = SupportedCultures[SelectedIndex];
		UKismetInternationalizationLibrary::SetCurrentLanguage(NewCulture, bSaveToDisk);
		if (bSaveToDisk)
		{
			SavedCulture = NewCulture;
		}
	}
}

void ULanguageOptionPanel::ApplySettingsFromSavedData()
{
	Super::ApplySettingsFromSavedData();
	
	UKismetInternationalizationLibrary::SetCurrentLanguage(SavedCulture, false);
}

bool ULanguageOptionPanel::IsDirty() const
{
	if (Super::IsDirty())
	{
		return true;
	}
	
	// Selecting a language applies it at once, so the live language differs from the saved one until Apply
	return UKismetInternationalizationLibrary::GetCurrentLanguage() != SavedCulture;
}

void ULanguageOptionPanel::OnLanguageRotated(int32 Value, ERotatorDirection RotatorDir)
{
	// if select a language, applied to the game immediately
	ApplySettingsFromUI(false);
	OnSettingsChanged.Broadcast();
}
