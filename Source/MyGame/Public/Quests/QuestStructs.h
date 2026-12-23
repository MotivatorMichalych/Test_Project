#pragma once


#include "CoreMinimal.h"
#include "QuestStructs.generated.h"


USTRUCT(BlueprintType)
struct FReachTaskData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid TaskID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<AActor> TargetActorSoftRef;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int TargetProximity;
};


USTRUCT(BlueprintType)
struct FInteractTaskData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid TaskID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FName> TargetTags;
};


USTRUCT(BlueprintType)
struct FInteractPayload
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FName> Tags;
};


USTRUCT(BlueprintType)
struct FKillTaskData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid TaskID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FName> TargetTags;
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
struct FGetItemTaskData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid TaskID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString ItemID;
};


USTRUCT(BlueprintType)
struct FGetItemPayload
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString ItemID;
};


USTRUCT(BlueprintType)
struct FSurviveTaskData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid TaskID;
};


USTRUCT(BlueprintType)
struct FFollowTaskData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid TaskID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* EscortNPCRef;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* TargetLocationActorRef;
};


USTRUCT(BlueprintType)
struct FTalkTaskData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid TaskID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<AActor> TargetNPCSoftRef;
};
