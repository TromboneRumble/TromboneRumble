// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "OptionPanelBase.generated.h"

class USaveManagerSubsystem;
class UCommonTextBlock;
class UCommonButtonBase;

UCLASS(Abstract)
class TROMBONERUMBLE_API UOptionPanelBase : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
public:
	
	/** Refresh the UI from the current settings on construct, which runs on every popup open */
	UPROPERTY(EditAnywhere, Category = "Options")
	bool bRefreshUIOnConstruct = true;
	
	/** Reapply the saved settings on destruct, which runs on every popup close. Panels that apply changes live need it */
	UPROPERTY(EditAnywhere, Category = "Options")
	bool bRestoreSavedSettingsOnDestruct = true;
	
public:
	
	/** Synchronize ui from saved data */
	virtual void RefreshUI();

	/**
	 * Apply the values from the UI to the actual settings.
	 * @param bSaveToDisk if true, changes will be saved to the disk.
	 */
	virtual void ApplySettingsFromUI(bool bSaveToDisk = true);
	
	/** Apply the values from the saved data */
	virtual void ApplySettingsFromSavedData();
	
	/** @return Whether there are any changes in this options panel */
	virtual bool IsDirty() const { return false; }

	/** @return The row widget that should receive focus first when this panel is shown. */
	virtual UWidget* GetFirstFocusRow() const { return nullptr; }

protected:

	/** Registers the widget events. e.g. button click events. */
	virtual void Register();

	/** Unregisters the widget events. e.g. button click events. */
	virtual void Unregister();
	
protected:
	
	UPROPERTY()
	TObjectPtr<USaveManagerSubsystem> SaveManagerSubsystem;

protected:
	
	//~ Begin UUserWidget Interface
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	//~ End UUserWidget Interface

	//~ Begin UCommonActivatableWidget Interface
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	//~ End UCommonActivatableWidget Interface
	
};
