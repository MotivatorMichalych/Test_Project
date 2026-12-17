#pragma once


#include "CoreMinimal.h"
#include "ReachTaskData.generated.h"


USTRUCT(BlueprintType)
struct FReachTaskData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<AActor> TargetActorSoftRef;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int TargetProximity;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGuid TaskID;
};
