// Copyright (C) 2026 biksari studio. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Items/InstrumentBase.h"
#include "InstrumentTrombone.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class TROMBONERUMBLE_API AInstrumentTrombone : public AInstrumentBase
{
	GENERATED_BODY()
protected:
	virtual float CalculateScore(ENoteResult InNoteResult, int32 CurrentCombo) override;
};
