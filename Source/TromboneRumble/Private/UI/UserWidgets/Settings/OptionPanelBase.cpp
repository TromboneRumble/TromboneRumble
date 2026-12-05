// Copyright (C) 2026 biksari studio. All Rights Reserved.

#include "UI/UserWidgets/Settings/OptionPanelBase.h"
#include "Subsystems/SaveManagerSubsystem.h"
#include "CommonButtonBase.h"

UWidget* UOptionPanelBase::NativeGetDesiredFocusTarget() const
{
	return GetFirstFocusRow();
}

void UOptionPanelBase::NativeConstruct()
{
	Super::NativeConstruct();
	
	SaveManagerSubsystem = GetGameInstance()->GetSubsystem<USaveManagerSubsystem>();
	
	// Runs on every popup open
	RefreshUI();
}

void UOptionPanelBase::NativeDestruct()
{
	// Undo live changes that were not applied
	ApplySettingsFromSavedData();
	
	Super::NativeDestruct();
}