// Fill out your copyright notice in the Description page of Project Settings.


#include "Quests/QuestSubsystem.h"
#include "Kismet/GameplayStatics.h"


UE_DEFINE_GAMEPLAY_TAG(InteractChannel, "Channel.Interact")
UE_DEFINE_GAMEPLAY_TAG(KillChannel, "Channel.Kill")
UE_DEFINE_GAMEPLAY_TAG(GetItemChannel, "Channel.GetItem")


void UQuestSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}


void UQuestSubsystem::Deinitialize()
{
	Super::Deinitialize();
}


TStatId UQuestSubsystem::GetStatId() const
{
	return TStatId();
}


void UQuestSubsystem::Tick(float DeltaTime)
{
	if (!PlayerPawnRef)
	{
		PlayerPawnRef = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	}
	
	// process active reach tasks and check completion
	if (PlayerPawnRef)
	{
		auto ReachTasksBackup = ReachTasksDataArray;
		for (auto ReachTaskData : ReachTasksBackup)
		{
			if (ReachTaskData.TargetActorSoftRef.IsPending()) { continue; }
			
			AActor* TargetRef = ReachTaskData.TargetActorSoftRef.Get();
			
			FVector PlayerLocation = PlayerPawnRef->GetActorLocation();
			FVector TargetLocation = TargetRef->GetActorLocation();
			float Distance = (PlayerLocation - TargetLocation).Length();
			
			if (Distance <= ReachTaskData.TargetProximity)
			{
				CompleteTask(ReachTaskData.TaskID);
			}
		}
	}
	
	// get a ref and register listeners to Gameplay Messaging System
	if (!MessageSubsystem)
	{
		MessageSubsystem = &UGameplayMessageSubsystem::Get(this);
		
		MessageSubsystem->RegisterListener(InteractChannel, this, &UQuestSubsystem::OnInteract);
		MessageSubsystem->RegisterListener(KillChannel, this, &UQuestSubsystem::OnKill);
		MessageSubsystem->RegisterListener(GetItemChannel, this, &UQuestSubsystem::OnGetItem);
	}
	
	// DEBUG output active tasks
	if (GEngine)
	{
		for (auto ReachTaskData : ReachTasksDataArray)
		{
			if (ReachTaskData.TargetActorSoftRef.IsPending()) { continue; }
			
			AActor* TargetRef = ReachTaskData.TargetActorSoftRef.Get();
			
			GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				"Reach " + AActor::GetDebugName(TargetRef));
		}
		for (auto InteractTaskData : InteractTasksDataArray)
		{
			GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				"Interact " + InteractTaskData.TargetTags[0].ToString());
		}
		for (auto KillTaskData : KillTasksDataArray)
		{
			GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				"Kill " + KillTaskData.TargetTags[0].ToString());
		}
		for (auto GetItemTaskData : GetItemsTasksDataArray)
		{
			GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				"Get item " + GetItemTaskData.ItemID);
		}
		for (auto SurviveTaskData : SurviveTasksDataArray)
		{
			GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				"Survive");
		}
		for (auto FollowTaskData : FollowTasksDataArray)
		{
			GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				"Follow " + AActor::GetDebugName(FollowTaskData.EscortNPCRef)
				+ " to " + AActor::GetDebugName(FollowTaskData.TargetLocationActorRef));
		}
		for (auto TalkTaskData : TalkTasksDataArray)
		{
			if (TalkTaskData.TargetNPCSoftRef.IsPending()) { continue; }
			
			AActor* TargetRef = TalkTaskData.TargetNPCSoftRef.Get();
			
			GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				"Talk to " + AActor::GetDebugName(TargetRef));
		}
	}
}


void UQuestSubsystem::CompleteTask(FGuid TaskID)
{
	UE_LOG(LogTemp, Log, TEXT("Reach num: %d, Interact num: %d"), ReachTasksDataArray.Num(), InteractTasksDataArray.Num())
	for (int i = 0; i < ReachTasksDataArray.Num(); i++)
	{
		auto CurrentTask = ReachTasksDataArray[i];
		
		if (CurrentTask.TaskID == TaskID)
		{
			ReachTasksDataArray.RemoveAt(i);
			TaskComplete.Broadcast(TaskID);
			return;
		}
	}
	for (int i = 0; i < InteractTasksDataArray.Num(); i++)
	{
		auto CurrentTask = InteractTasksDataArray[i];
		
		if (CurrentTask.TaskID == TaskID)
		{
			InteractTasksDataArray.RemoveAt(i);
			TaskComplete.Broadcast(TaskID);
			return;
		}
	}
	for (int i = 0; i < KillTasksDataArray.Num(); i++)
	{
		auto CurrentTask = KillTasksDataArray[i];
		
		if (CurrentTask.TaskID == TaskID) {
			KillTasksDataArray.RemoveAt(i);
			TaskComplete.Broadcast(TaskID);
			return;
		}
	}
	for (int i = 0; i < GetItemsTasksDataArray.Num(); i++)
	{
		auto CurrentTask = GetItemsTasksDataArray[i];
		
		if (CurrentTask.TaskID == TaskID)
		{
			GetItemsTasksDataArray.RemoveAt(i);
			TaskComplete.Broadcast(TaskID);
			return;
		}
	}
	for (int i = 0; i < SurviveTasksDataArray.Num(); i++)
	{
		auto CurrentTask = SurviveTasksDataArray[i];
		
		if (CurrentTask.TaskID == TaskID)
		{
			SurviveTasksDataArray.RemoveAt(i);
			TaskComplete.Broadcast(TaskID);
			return;
		}
	}
	for (int i = 0; i < FollowTasksDataArray.Num(); i++)
	{
		auto CurrentTask = FollowTasksDataArray[i];
		
		if (CurrentTask.TaskID == TaskID)
		{
			FollowTasksDataArray.RemoveAt(i);
			TaskComplete.Broadcast(TaskID);
			return;
		}
	}
	for (int i = 0; i < TalkTasksDataArray.Num(); i++)
	{
		auto CurrentTask = TalkTasksDataArray[i];
		
		if (CurrentTask.TaskID == TaskID)
		{
			TalkTasksDataArray.RemoveAt(i);
			TaskComplete.Broadcast(TaskID);
			return;
		}
	}
}


FGuid UQuestSubsystem::AddReachTask(FReachTaskData TaskData)
{
	FGuid TaskID = FGuid::NewGuid();
	TaskData.TaskID = TaskID;
	
	ReachTasksDataArray.Add(TaskData);
	
	return TaskID;
}


FGuid UQuestSubsystem::AddInteractTask(FInteractTaskData TaskData)
{
	FGuid TaskID = FGuid::NewGuid();
	TaskData.TaskID = TaskID;
	
	InteractTasksDataArray.Add(TaskData);
	
	return TaskID;
}


FGuid UQuestSubsystem::AddKillTask(FKillTaskData TaskData)
{
	FGuid TaskID = FGuid::NewGuid();
	TaskData.TaskID = TaskID;
	
	KillTasksDataArray.Add(TaskData);
	
	return TaskID;
}


FGuid UQuestSubsystem::AddGetItemTask(FGetItemTaskData TaskData)
{
	FGuid TaskID = FGuid::NewGuid();
	TaskData.TaskID = TaskID;
	
	GetItemsTasksDataArray.Add(TaskData);
	
	return TaskID;
}


FGuid UQuestSubsystem::AddSurviveTask(FSurviveTaskData TaskData)
{
	FGuid TaskID = FGuid::NewGuid();
	TaskData.TaskID = TaskID;
	
	SurviveTasksDataArray.Add(TaskData);
	
	return TaskID;
}


FGuid UQuestSubsystem::AddFollowTask(FFollowTaskData TaskData)
{
	FGuid TaskID = FGuid::NewGuid();
	TaskData.TaskID = TaskID;
	
	FollowTasksDataArray.Add(TaskData);
	
	return TaskID;
}


FGuid UQuestSubsystem::AddTalkTask(FTalkTaskData TaskData)
{
	FGuid TaskID = FGuid::NewGuid();
	TaskData.TaskID = TaskID;
	
	TalkTasksDataArray.Add(TaskData);
	
	return TaskID;
}


// check for completion of an interact task
void UQuestSubsystem::OnInteract(FGameplayTag Channel, const FInteractPayload& Payload)
{
	auto TargetTags = Payload.Tags;
	
	auto InteractTasksBackup = InteractTasksDataArray;
	for (auto CurrentTaskData : InteractTasksBackup)
	{
		for (auto CurrentTargetTag : CurrentTaskData.TargetTags)
		{
			for (auto InTargetTag : TargetTags)
			{
				if (CurrentTargetTag == InTargetTag)
				{
					CompleteTask(CurrentTaskData.TaskID);
					return;
				}
			}
		}
	}
}


void UQuestSubsystem::OnKill(FGameplayTag Channel, const FKillPayload& Payload)
{
	auto TargetTags = Payload.Tags;
	
	auto KillTasksBackup = KillTasksDataArray;
	for (auto CurrentTaskData : KillTasksBackup)
	{
		for (auto CurrentTargetTag : CurrentTaskData.TargetTags)
		{
			for (auto InTargetTag : TargetTags)
			{
				if (CurrentTargetTag == InTargetTag)
				{
					CompleteTask(CurrentTaskData.TaskID);
					return;
				}
			}
		}
	}
}


void UQuestSubsystem::OnGetItem(FGameplayTag Channel, const FGetItemPayload& Payload)
{
	auto TargetID = Payload.ItemID;
	
	auto GetItemTasksBackup = GetItemsTasksDataArray;
	for (auto CurrentTaskData : GetItemTasksBackup)
	{
		if (TargetID == CurrentTaskData.ItemID)
		{
			CompleteTask(CurrentTaskData.TaskID);
			return;
		}
	}
}
