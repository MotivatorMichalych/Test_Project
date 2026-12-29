#pragma once


#include "CoreMinimal.h"
#include "QuestEnums.h"
#include "QuestStructs.generated.h"


class UQuestFlowAsset;

USTRUCT(BlueprintType)
struct FTaskData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid TaskID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ETaskType TaskType;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Description;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ParentQuestID;
	
	// reach task data
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<AActor> Reach_TargetActorSoftRef;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int Reach_TargetProximity;
	
	// interact task data
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FName> Interact_TargetTags;
	
	// kill task data
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FName> Kill_TargetTags;
	
	// get item task data
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString GetItem_ItemID;
	
	// follow task data
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* Follow_EscortNPCRef;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* Follow_TargetLocationActorRef;
	
	// talk task data
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<AActor> Talk_TargetNPCSoftRef;
};


USTRUCT(BlueprintType)
struct FInteractPayload
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FName> Tags;
};


USTRUCT(BlueprintType)
struct FKillPayload
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FName> Tags;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* KilledActorRef;
};


USTRUCT(BlueprintType)
struct FGetItemPayload
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString ItemID;
};


USTRUCT(BlueprintType)
struct FQuestData : public FTableRowBase
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Name;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Description;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EQuestType Type;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int RecommendedLevel;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int RewardXP;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int RewardGold;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FName> RewardItems;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName NextQuest;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsHidden;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UQuestFlowAsset* FlowAsset;
};
