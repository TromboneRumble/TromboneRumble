// Copyright (C) 2026 biksari studio. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ItemEquipHandler.generated.h"

class AItemBase;

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UItemEquipHandler : public UInterface
{
	GENERATED_BODY()
};

class TROMBONERUMBLE_API IItemEquipHandler
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void HandleItemEquipped(APawn* EquippedPlayer, AItemBase* EquippedItem) = 0;
	virtual void HandleItemUnequipped(APawn* UnequippedPlayer, AItemBase* UnequippedItem) = 0;
};
