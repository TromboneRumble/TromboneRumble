// Copyright (C) 2026 biksari studio. All Rights Reserved.

#include "UI/UserWidgets/Popup/EscapePopup.h"
#include "EasySessionStatics.h"
#include "EasySessionSubsystem.h"
#include "Actors/ResetCollider.h"
#include "Characters/DefaultTromboneCharacter.h"
#include "Components/ActorComponents/ClientToServerRelayComponent.h"
#include "UI/UserWidgets/Common/CommonButtonBaseExtension.h"
#include "UI/UserWidgets/Popup/TwoButtonPopup.h"
#include "UI/UserWidgets/Settings/SettingPopup.h"
#include "Utilities/DebugHelper.h"
#include "Utilities/TromboneStatics.h"

UWidget* UEscapePopup::GetDefaultFocusWidget() const
{
	if (UWidget* Candidate = FirstFocusCandidate({ Button_Option, Button_Disconnect }))
	{
		return Candidate;
	}
	return Super::GetDefaultFocusWidget();
}

void UEscapePopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (Button_Option)
	{
		Button_Option->OnClicked().AddUObject(this, &ThisClass::HandleOptionButtonClicked);
	}
	if (Button_Disconnect)
	{
		Button_Disconnect->OnClicked().AddUObject(this, &ThisClass::HandleDisconnectButtonClicked);
	}
	if (Button_Teleport)
	{
		Button_Teleport->OnClicked().AddUObject(this, &ThisClass::HandleTeleportButtonClicked);
	}
}

void UEscapePopup::NativeConstruct()
{
	Super::NativeConstruct();

	// Checked on every open, since the level can change while the instance lives in the stack's pool
	if (Button_Teleport)
	{
		const bool bHasResetCollider = (AResetCollider::FindInLevel(this) != nullptr);
		Button_Teleport->SetVisibility(bHasResetCollider ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UEscapePopup::HandleOptionButtonClicked() const
{
	UTromboneStatics::ShowPopup<USettingPopup>(GetWorld());
}

void UEscapePopup::HandleDisconnectButtonClicked() const
{
	FTwoButtonPopupParams Params;
	Params.Title = ConfirmTitle;
	Params.Content = ConfirmDescription;
	Params.LeftButtonText = ConfirmLeftButton;
	Params.RightButtonText = ConfirmRightButton;

	Params.LeftCallback = [this]()
	{
		if (UEasySessionSubsystem* Sessions = UEasySessionStatics::GetEasySessionSubsystem(this))
		{
			Sessions->LeaveSession();
		}
	};

	UTromboneStatics::ShowPopup<UTwoButtonPopup>(GetWorld(), [Params](UTwoButtonPopup& Popup)
	{
		Popup.Init(Params);
	});
}

void UEscapePopup::HandleTeleportButtonClicked()
{
	FTwoButtonPopupParams Params;
	Params.Title = TeleportConfirmTitle;
	Params.Content = TeleportConfirmDescription;
	Params.LeftButtonText = ConfirmLeftButton;
	Params.RightButtonText = ConfirmRightButton;

	Params.LeftCallback = [this]()
	{
		RequestTeleportToResetPoint();
	};

	UTromboneStatics::ShowPopup<UTwoButtonPopup>(GetWorld(), [Params](UTwoButtonPopup& Popup)
	{
		Popup.Init(Params);
	});
}

void UEscapePopup::RequestTeleportToResetPoint()
{
	AResetCollider* ResetCollider = AResetCollider::FindInLevel(this);
	if (!ResetCollider)
	{
		LOG_WITH_CURRENT_CONTEXT(Warning, TEXT("No ResetCollider found in level"));
		return;
	}

	const APlayerController* PlayerController = GetOwningPlayer();
	ADefaultTromboneCharacter* LocalCharacter = Cast<ADefaultTromboneCharacter>(PlayerController ? PlayerController->GetPawn() : nullptr);
	if (!LocalCharacter)
	{
		LOG_WITH_CURRENT_CONTEXT(Warning, TEXT("No local character to teleport"));
		return;
	}

	if (LocalCharacter->HasAuthority())
	{
		// 리슨 서버 호스트는 서버 로직을 직접 실행
		ResetCollider->HandleServerRPC(LocalCharacter);
	}
	else
	{
		// 클라이언트는 Owner 없는 월드 액터에 Server RPC를 직접 호출할 수 없으므로 relay 경유
		if (UClientToServerRelayComponent* Relay = LocalCharacter->GetClientToServerRelayComponent())
		{
			Relay->Server_SendRPCRequest(ResetCollider);
		}
	}

	// 비상탈출 후 게임 화면으로 복귀. 확인 팝업과 ESC를 한 번의 전환으로 함께 닫는다
	UTromboneStatics::CloseAllPopups(this);
}
