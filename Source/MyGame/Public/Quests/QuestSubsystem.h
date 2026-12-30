// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "CoreMinimal.h"
#include "NativeGameplayTags.h"
#include "QuestStructs.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "Subsystems/WorldSubsystem.h"
#include "Flow/Public/FlowSubsystem.h"
#include "Flow/Public/FlowAsset.h"
#include "QuestSubsystem.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FQuestAdded);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FQuestCompleted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTaskAdded);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTaskComplete, FGuid, TaskID);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(InteractChannel)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(KillChannel)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(GetItemChannel)
/**
 * 
 */
UCLASS()
class MYGAME_API UQuestSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()
	
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	
public:
	
	// properties
	
	UPROPERTY()
	TArray<FTaskData> TasksDataArray;
	
	UPROPERTY()
	APawn* PlayerPawnRef;
	
	UPROPERTY()
	UGameplayMessageSubsystem* MessageSubsystem;
	
	UPROPERTY()
	UFlowSubsystem* FlowSubsystem;
	
	UPROPERTY()
	TArray<FName> QuestIDsInProgress;
	
	UPROPERTY()
	TArray<FName> QuestIDsCompleted;
	
	UPROPERTY()
	UDataTable* QuestsDataTable;
	
	// functions
	
	UFUNCTION(BlueprintCallable)
	void CompleteTask(FGuid TaskID);
	
	UFUNCTION(BlueprintCallable)
	FGuid AddTask(FTaskData TaskData);
	
	UFUNCTION(BlueprintCallable)
	void AddQuest(FName QuestID);
	
	UFUNCTION(BlueprintCallable)
	FQuestData GetQuestData(FName QuestID);
	
	UFUNCTION(BlueprintCallable)
	TArray<FQuestData> GetInProgressQuests();
	
	UFUNCTION(BlueprintCallable)
	TArray<FQuestData> GetCompletedQuests();
	
	UFUNCTION(BlueprintCallable)
	TArray<FTaskData> GetAllTasks();
	
	UFUNCTION(BlueprintCallable)
	TArray<FTaskData> GetTasksByQuestID(FName QuestID);
	
	UFUNCTION(BlueprintCallable)
	void CompleteQuest(FName QuestID);
	
	UFUNCTION()
	static UQuestSubsystem* Get(const UObject* WorldContextObject);
	
	// delegates
	
	UPROPERTY(BlueprintAssignable)
	FQuestAdded QuestAdded;
	
	UPROPERTY(BlueprintAssignable)
	FQuestCompleted QuestComplete;
	
	UPROPERTY(BlueprintAssignable)
	FTaskAdded TaskAdded;
	
	UPROPERTY(BlueprintAssignable)
	FTaskComplete TaskComplete;
	
	// listeners
	
	UFUNCTION()
	void OnInteract(FGameplayTag Channel, const FInteractPayload& Payload);
	
	UFUNCTION()
	void OnKill(FGameplayTag Channel, const FKillPayload& Payload);
	
	UFUNCTION()
	void OnGetItem(FGameplayTag Channel, const FGetItemPayload& Payload);
};


UCLASS(BlueprintType, Blueprintable)
class UQuestFlowAsset : public UFlowAsset
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName QuestID;
	
	UFUNCTION()
	virtual void FinishFlow(const EFlowFinishPolicy InFinishPolicy, const bool bRemoveInstance = true) override;
};
