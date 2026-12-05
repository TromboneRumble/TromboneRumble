// Copyright (C) 2026 biksari studio. All Rights Reserved.

#include "UI/UserWidgets/Popup/TwoButtonPopup.h"
#include "CommonTextBlock.h"
#include "UI/UserWidgets/Common/CommonButtonBaseExtension.h"

void UTwoButtonPopup::Init(const FTwoButtonPopupParams& InParams)
{
	if (Text_Title)
	{
		Text_Title->SetText(InParams.Title);
	}
	if (Text_Content)
	{
		Text_Content->SetText(InParams.Content);
	}
	if (Button_Left)
	{
		Button_Left->SetText(InParams.LeftButtonText);
	}
	if (Button_Right)
	{
		Button_Right->SetText(InParams.RightButtonText);
	}
	
	LeftCallback = InParams.LeftCallback;
	RightCallback = InParams.RightCallback;
	
	bShouldCloseOnLeftButtonClick = InParams.bCloseOnLeftButtonClick;
	bShouldCloseOnRightButtonClick = InParams.bCloseOnRightButtonClick;
}

UWidget* UTwoButtonPopup::GetDefaultFocusWidget() const
{
	// Prefer the right (confirm) button by convention
	if (UWidget* Candidate = FirstFocusCandidate({ Button_Right, Button_Left }))
	{
		return Candidate;
	}
	return Super::GetDefaultFocusWidget();
}

void UTwoButtonPopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (Button_Left)
	{
		Button_Left->OnClicked().AddUObject(this, &ThisClass::HandleLeftButtonClicked);
	}
	if (Button_Right)
	{
		Button_Right->OnClicked().AddUObject(this, &ThisClass::HandleRightButtonClicked);
	}
}

void UTwoButtonPopup::NativeDestruct()
{
	// The stack reuses this instance. A show without Init must not keep the last caller's text and callbacks.
	// Cleared here rather than on deactivation, since a callback may cover this popup with another one
	Init(FTwoButtonPopupParams());

	Super::NativeDestruct();
}

void UTwoButtonPopup::HandleLeftButtonClicked()
{
	const TFunction<void()> LocalCallback = LeftCallback;
	
	if (bShouldCloseOnLeftButtonClick)
	{
		ClosePopup(true);
	}
	
	if (LocalCallback)
	{
		LocalCallback();
	}
}

void UTwoButtonPopup::HandleRightButtonClicked()
{
	const TFunction<void()> LocalCallback = RightCallback;

	if (bShouldCloseOnRightButtonClick)
	{
		ClosePopup(true);
	}
    
	if (LocalCallback)
	{
		LocalCallback();
	}
}