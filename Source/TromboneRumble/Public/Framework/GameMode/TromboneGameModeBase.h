// Copyright (C) 2026 biksari studio. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TromboneGameModeBase.generated.h"

UCLASS()
class TROMBONERUMBLE_API ATromboneGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:

	/** Default constructor. */
	ATromboneGameModeBase();
	
public:

	// ~ Begin AGameModeBase interface
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* ExitedPlayer) override;
	virtual bool AllowCheats(APlayerController* PC) override;
	// ~ End AGameModeBase interface
	
};
