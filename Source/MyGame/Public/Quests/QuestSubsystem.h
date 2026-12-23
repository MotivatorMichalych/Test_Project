// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "CoreMinimal.h"
#include "NativeGameplayTags.h"
#include "QuestStructs.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "Subsystems/WorldSubsystem.h"
#include "QuestSubsystem.generated.h"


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
	
	UPROPERTY()
	TArray<FReachTaskData> ReachTasksDataArray;
	
	UPROPERTY()
	TArray<FInteractTaskData> InteractTasksDataArray;
	
	UPROPERTY()
	TArray<FKillTaskData> KillTasksDataArray;
	
	UPROPERTY()
	TArray<FGetItemTaskData> GetItemsTasksDataArray;
	
	UPROPERTY()
	TArray<FSurviveTaskData> SurviveTasksDataArray;
	
	UPROPERTY()
	TArray<FFollowTaskData> FollowTasksDataArray;
	
	UPROPERTY()
	TArray<FTalkTaskData> TalkTasksDataArray;
	
	UPROPERTY()
	APawn* PlayerPawnRef;
	
	UPROPERTY()
	UGameplayMessageSubsystem* MessageSubsystem;
	
	UPROPERTY(BlueprintAssignable)
	FTaskComplete TaskComplete;
	
	UFUNCTION(BlueprintCallable)
	void CompleteTask(FGuid TaskID);
	
	UFUNCTION(BlueprintCallable)
	FGuid AddReachTask(FReachTaskData TaskData);
	
	UFUNCTION(BlueprintCallable)
	FGuid AddInteractTask(FInteractTaskData TaskData);
	
	UFUNCTION(BlueprintCallable)
	FGuid AddKillTask(FKillTaskData TaskData);
	
	UFUNCTION(BlueprintCallable)
	FGuid AddGetItemTask(FGetItemTaskData TaskData);
	
	UFUNCTION(BlueprintCallable)
	FGuid AddSurviveTask(FSurviveTaskData TaskData);
	
	UFUNCTION(BlueprintCallable)
	FGuid AddFollowTask(FFollowTaskData TaskData);
	
	UFUNCTION(BlueprintCallable)
	FGuid AddTalkTask(FTalkTaskData TaskData);
	
	UFUNCTION()
	void OnInteract(FGameplayTag Channel, const FInteractPayload& Payload);
	
	UFUNCTION()
	void OnKill(FGameplayTag Channel, const FKillPayload& Payload);
	
	UFUNCTION()
	void OnGetItem(FGameplayTag CHannel, const FGetItemPayload& Payload);
};
