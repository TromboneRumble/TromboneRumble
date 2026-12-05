// Copyright (C) 2026 biksari studio. All Rights Reserved.

#include "Framework/GameMode/TutorialGameMode.h"
#include "Data/QuestData.h"
#include "Items/InstrumentBase.h"
#include "Subsystems/WorldSubsystem/TutorialWorldSubsystem.h"
#include "Utilities/Defines.h"

void ATutorialGameMode::HandleItemEquipped(APawn* EquippedPlayer, AItemBase* EquippedItem)
{
	if (!EquippedPlayer || !EquippedItem) return;
	
	if (!EquippedItem->IsA<AInstrumentBase>()) return;
	
	if (UTutorialWorldSubsystem* TutorialSub = GetWorld()->GetSubsystem<UTutorialWorldSubsystem>())
	{
		TutorialSub->ReportAction(EQuestConditionType::EquipInstrument, EQuestConditionParamType::Any, FString());
	}
}

void ATutorialGameMode::HandleItemUnequipped(APawn* UnequippedPlayer, AItemBase* UnequippedItem)
{
}
