// Fill out your copyright notice in the Description page of Project Settings.


#include "Quests/QuestSubsystem.h"


FGuid UQuestSubsystem::AddReachTask(FReachTaskData TaskData)
{
	FGuid TaskID = FGuid::NewGuid();
	TaskData.TaskID = TaskID;
	
	ReachTasksDataArray.Add(TaskData);
	
	return TaskID;
}

void UQuestSubsystem::CompleteReachTask(FGuid TaskID)
{
	for (int i = 0; i <= ReachTasksDataArray.Num(); i++)
	{
		auto CurrentTask = ReachTasksDataArray[i];
		
		if (CurrentTask.TaskID == TaskID)
		{
			ReachTasksDataArray.RemoveAt(i);
			break;
		}
	}
}
