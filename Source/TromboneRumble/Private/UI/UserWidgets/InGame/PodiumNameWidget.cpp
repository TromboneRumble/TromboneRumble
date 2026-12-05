// Copyright (C) 2026 biksari studio. All Rights Reserved.


#include "UI/UserWidgets/InGame/PodiumNameWidget.h"
#include "Components/TextBlock.h"

void UPodiumNameWidget::SetPlayerName(const FString& InName)
{
	if (PlayerNameText)
	{
		PlayerNameText->SetText(FText::FromString(InName));
	}
}
