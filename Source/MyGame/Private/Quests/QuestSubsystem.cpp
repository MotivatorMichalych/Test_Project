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
		auto TasksBackup = TasksDataArray;
		for (auto TaskData: TasksBackup)
		{
			if (TaskData.TaskType != ETaskType::Reach) continue;
			if (TaskData.Reach_TargetActorSoftRef.IsPending()) continue;
			
			AActor* TargetRef = TaskData.Reach_TargetActorSoftRef.Get();
			
			FVector PlayerLocation = PlayerPawnRef->GetActorLocation();
			FVector TargetLocation = TargetRef->GetActorLocation();
			float Distance = (PlayerLocation - TargetLocation).Length();
			
			if (Distance <= TaskData.Reach_TargetProximity)
			{
				CompleteTask(TaskData.TaskID);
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
		for (auto TaskData : TasksDataArray)
		{
			switch (TaskData.TaskType) {
			case ETaskType::Reach:
				{
					if (TaskData.Reach_TargetActorSoftRef.IsPending()) { continue; }
			
					AActor* TargetRef = TaskData.Reach_TargetActorSoftRef.Get();
			
					GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
					"Reach " + AActor::GetDebugName(TargetRef));
				}
				break;
			case ETaskType::Interact:
				{
					GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				   "Interact " + TaskData.Interact_TargetTags[0].ToString());
					break;
				}
			case ETaskType::Kill:
				{
					GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				   "Kill " + TaskData.Kill_TargetTags[0].ToString());
					break;
				}
			case ETaskType::GetItem:
				{
					GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				   "Get item " + TaskData.GetItem_ItemID);
					break;
				}
			case ETaskType::Survive:
				{
					GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				   "Survive");
					break;
				}
			case ETaskType::Follow:
				{
					GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
				   "Follow " + AActor::GetDebugName(TaskData.Follow_EscortNPCRef)
				   + " to " + AActor::GetDebugName(TaskData.Follow_TargetLocationActorRef));
					break;
				}
			case ETaskType::Talk:
				{
					if (TaskData.Talk_TargetNPCSoftRef.IsPending()) { continue; }
			
					AActor* TargetRef = TaskData.Talk_TargetNPCSoftRef.Get();
			
					GEngine->AddOnScreenDebugMessage(INDEX_NONE, 0, FColor::Yellow,
						"Talk to " + AActor::GetDebugName(TargetRef));
					break;
				}
			default:
				break;
			}
		}
	}
}


void UQuestSubsystem::CompleteTask(FGuid TaskID)
{
	for (int i = 0; i < TasksDataArray.Num(); i++)
	{
		auto CurrentTask = TasksDataArray[i];
		
		if (CurrentTask.TaskID == TaskID)
		{
			TasksDataArray.RemoveAt(i);
			TaskComplete.Broadcast(TaskID);
			return;
		}
	}
}


FGuid UQuestSubsystem::AddTask(FTaskData TaskData)
{
	FGuid TaskID = FGuid::NewGuid();
	TaskData.TaskID = TaskID;
	
	TasksDataArray.Add(TaskData);
	
	return TaskID;
}


// check for completion of an interact task
void UQuestSubsystem::OnInteract(FGameplayTag Channel, const FInteractPayload& Payload)
{
	auto TargetTags = Payload.Tags;
	
	auto TasksBackup = TasksDataArray;
	for (auto CurrentTaskData : TasksBackup)
	{
		if (CurrentTaskData.TaskType != ETaskType::Interact) continue;
		
		for (auto CurrentTargetTag : CurrentTaskData.Interact_TargetTags)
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
	
	auto TasksBackup = TasksDataArray;
	for (auto CurrentTaskData : TasksBackup)
	{
		if (CurrentTaskData.TaskType != ETaskType::Kill) continue;
		
		for (auto CurrentTargetTag : CurrentTaskData.Kill_TargetTags)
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
	
	auto TasksBackup = TasksDataArray;
	for (auto CurrentTaskData : TasksBackup)
	{
		if (CurrentTaskData.TaskType != ETaskType::GetItem) continue;
		
		if (TargetID == CurrentTaskData.GetItem_ItemID)
		{
			CompleteTask(CurrentTaskData.TaskID);
			return;
		}
	}
}
