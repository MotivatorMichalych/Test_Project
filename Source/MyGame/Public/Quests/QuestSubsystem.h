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
	
	UFUNCTION()
	void OnInteract(FGameplayTag Channel, const FInteractPayload& Payload);
};
