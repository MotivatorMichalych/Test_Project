// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "CoreMinimal.h"
#include "ReachTaskData.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "QuestSubsystem.generated.h"


/**
 * 
 */
UCLASS()
class MYGAME_API UQuestSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	UPROPERTY()
	TArray<FReachTaskData> ReachTasksDataArray;
	
	UFUNCTION(BlueprintCallable)
	FGuid AddReachTask(FReachTaskData TaskData);
	
	UFUNCTION(BlueprintCallable)
	void CompleteReachTask(FGuid TaskID);
};
