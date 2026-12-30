// Fill out your copyright notice in the Description page of Project Settings.


#include "Quests/QuestSubsystem.h"
#include "Kismet/GameplayStatics.h"


// #define DEBUG_OUT


UE_DEFINE_GAMEPLAY_TAG(InteractChannel, "Channel.Interact")
UE_DEFINE_GAMEPLAY_TAG(KillChannel, "Channel.Kill")
UE_DEFINE_GAMEPLAY_TAG(GetItemChannel, "Channel.GetItem")


void UQuestSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	QuestsDataTable = Cast<UDataTable>(StaticLoadObject(UDataTable::StaticClass(), nullptr, 
		TEXT("/Game/_Project/QuestData/DataTables/DT_QuestsData.DT_QuestsData")));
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
	// get a ref to flow subsystem
	if (!FlowSubsystem)
	{		
		UWorld* World = GEngine->GetWorldFromContextObject(this, EGetWorldErrorMode::Assert);
		check(World);
		UFlowSubsystem* Subsystem = UGameInstance::GetSubsystem<UFlowSubsystem>(World->GetGameInstance());
		check(Subsystem);
		FlowSubsystem = Subsystem;
	}
	
#ifdef DEBUG_OUT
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
#endif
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
	
	TaskAdded.Broadcast();
	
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


void UQuestSubsystem::AddQuest(FName QuestID)
{
	QuestIDsInProgress.Add(QuestID);
	
	FQuestData NewQuestData = GetQuestData(QuestID);
	
	NewQuestData.FlowAsset->QuestID = QuestID;
	
	FlowSubsystem->StartRootFlow(
		this, NewQuestData.FlowAsset, nullptr, false);
	
	QuestAdded.Broadcast();
}


FQuestData UQuestSubsystem::GetQuestData(FName QuestID)
{	
	// get new active quest data
	FQuestData QuestData = *QuestsDataTable->FindRow<FQuestData>(
		QuestID, TEXT("quest row not found"));
	
	return QuestData;
}


TArray<FQuestData> UQuestSubsystem::GetInProgressQuests()
{
	TArray<FQuestData> InProgressQuests;
	
	for (auto QuestID : QuestIDsInProgress)
	{
		InProgressQuests.Add(GetQuestData(QuestID));
	}
	
	return InProgressQuests;
}


TArray<FQuestData> UQuestSubsystem::GetCompletedQuests()
{
	TArray<FQuestData> CompletedQuests;
	
	for (auto QuestID : QuestIDsCompleted)
	{
		CompletedQuests.Add(GetQuestData(QuestID));
	}
	
	return CompletedQuests;
}


TArray<FTaskData> UQuestSubsystem::GetAllTasks()
{
	return TasksDataArray;
}


TArray<FTaskData> UQuestSubsystem::GetTasksByQuestID(FName QuestID)
{
	TArray<FTaskData> Tasks;
	
	for (auto TaskData : TasksDataArray)
	{
		if (TaskData.ParentQuestID == QuestID)
		{
			Tasks.Add(TaskData);
		}
	}
	
	return Tasks;
}


void UQuestSubsystem::CompleteQuest(FName QuestID)
{
	QuestIDsCompleted.Add(QuestID);
	QuestIDsInProgress.Remove(QuestID);
	
	FQuestData QuestData = GetQuestData(QuestID);
	
	if (!QuestData.NextQuest.IsNone())
	{
		AddQuest(QuestData.NextQuest);
	}
	
	QuestComplete.Broadcast();
}


UQuestSubsystem* UQuestSubsystem::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
	check(World);
	UQuestSubsystem* QuestSubsystem = World->GetSubsystem<UQuestSubsystem>();
	check(QuestSubsystem);
	return QuestSubsystem;
}


void UQuestFlowAsset::FinishFlow(const EFlowFinishPolicy InFinishPolicy, const bool bRemoveInstance)
{
	UQuestSubsystem* QuestSubsystem = UQuestSubsystem::Get(this);
	
	QuestSubsystem->CompleteQuest(QuestID);
	
	GEngine->AddOnScreenDebugMessage(INDEX_NONE, 10, FColor::Green, TEXT("QUEST COMPLETE"));
	
	Super::FinishFlow(InFinishPolicy, bRemoveInstance);
}
