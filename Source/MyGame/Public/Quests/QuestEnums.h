#pragma once


#include "CoreMinimal.h"
#include "QuestEnums.generated.h"


UENUM(BlueprintType)
enum class ETaskType : uint8
{
	Reach,
	Interact,
	Kill,
	GetItem,
	Survive,
	Follow,
	Talk,
};


UENUM(BlueprintType)
enum class EQuestType : uint8
{
	MainQuest,
	SideQuest,
	Contract,
	CollectibleQuest,
	OpenWorldQuest,
};
