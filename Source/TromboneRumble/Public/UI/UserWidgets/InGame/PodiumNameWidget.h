// Copyright (C) 2026 biksari studio. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PodiumNameWidget.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class TROMBONERUMBLE_API UPodiumNameWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetPlayerName(const FString& InName);


protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PlayerNameText;
};
