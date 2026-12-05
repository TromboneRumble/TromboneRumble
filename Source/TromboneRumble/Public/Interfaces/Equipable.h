// Copyright (C) 2026 biksari studio. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Equipable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UEquipable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class TROMBONERUMBLE_API IEquipable
{
	GENERATED_BODY()


public:
	virtual void Equip(AActor* OwnerActor) = 0;
	virtual void Unequip(AActor* OwnerActor) = 0;
};
