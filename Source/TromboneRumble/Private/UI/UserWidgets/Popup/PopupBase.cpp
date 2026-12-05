// Copyright (C) 2026 biksari studio. All Rights Reserved.

#include "UI/UserWidgets/Popup/PopupBase.h"

#include "AkGameplayStatics.h"
#include "AkGameplayTypes.h"
#include "CommonButtonBase.h"
#include "UI/UserWidgets/Common/CommonButtonBaseExtension.h"

UPopupBase::UPopupBase()
{
	bIsBackHandler = true;
	bAutoRestoreFocus = true;
}

UWidget* UPopupBase::NativeGetDesiredFocusTarget() const
{
	return GetDefaultFocusWidget();
}

UWidget* UPopupBase::GetDefaultFocusWidget() const
{
	return FirstFocusCandidate({ Button_Close });
}

UWidget* UPopupBase::FirstFocusCandidate(std::initializer_list<UWidget*> Candidates)
{
	for (UWidget* Candidate : Candidates)
	{
		if (Candidate && Candidate->GetIsEnabled() && Candidate->IsVisible())
		{
			return Candidate;
		}
	}
	return nullptr;
}

void UPopupBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	// Keep gamepad focus inside the popup. The screen behind it is still painted and would be picked otherwise
	if (UWidget* Root = GetRootWidget())
	{
		Root->SetNavigationRuleBase(EUINavigation::Up, EUINavigationRule::Stop);
		Root->SetNavigationRuleBase(EUINavigation::Down, EUINavigationRule::Stop);
		Root->SetNavigationRuleBase(EUINavigation::Left, EUINavigationRule::Stop);
		Root->SetNavigationRuleBase(EUINavigation::Right, EUINavigationRule::Stop);
	}

	if (Button_Close)
	{
		Button_Close->OnClicked().AddUObject(this, &ThisClass::ClosePopup, false);
	}

	if (Button_Dim)
	{
		Button_Dim->SetIsEnabled(bCloseDim);
		Button_Dim->OnClicked().AddUObject(this, &ThisClass::ClosePopup, false);
	}
}

void UPopupBase::NativeConstruct()
{
	Super::NativeConstruct();

	// Open effects go here, not in NativeOnActivated, which runs again each time a popup above this one closes
	bIsClosing = false;
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);

	if (bPlayAnimation && FadeIn)
	{
		PlayAnimation(FadeIn);
	}

	if (bPlaySound && OpenSound)
	{
		UAkGameplayStatics::PostEvent(OpenSound, nullptr, 0, FOnAkPostEventCallback());
	}
}

void UPopupBase::NativeOnActivated()
{
	Super::NativeOnActivated();

	// ClosePopup ran while another popup covered this one, so its deactivation was a no-op. Finish the close now
	if (bIsClosing)
	{
		DeactivateWidget();
	}
}

void UPopupBase::OnAnimationFinished_Implementation(const UWidgetAnimation* Animation)
{
	Super::OnAnimationFinished_Implementation(Animation);
	
	if (Animation == FadeIn)
	{
		if (IsAnimationPlayingForward(FadeIn))
		{
			OnPopupOpenedEvent.Broadcast();
		}
		else
		{
			DeactivateWidget();
		}
	}
}

bool UPopupBase::NativeOnHandleBackAction()
{
	if (bAllowBackAction)
	{
		ClosePopup(false);
	}
	return true;
}

void UPopupBase::ClosePopup(const bool bCloseImmediately)
{
	if (bIsClosing) return;

	bIsClosing = true;
	OnPopupClosedEvent.Broadcast();

	if (bPlaySound && CloseSound)
	{
		UAkGameplayStatics::PostEvent(CloseSound, nullptr, 0, FOnAkPostEventCallback());
	}

	SetVisibility(ESlateVisibility::HitTestInvisible);

	if (bCloseImmediately || !bPlayAnimation || !FadeIn)
	{
		DeactivateWidget();
	}
	else
	{
		PlayAnimationReverse(FadeIn);
	}
}
