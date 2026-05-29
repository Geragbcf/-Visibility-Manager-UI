#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineTypes.h"
#include "ST_Obj.generated.h"

USTRUCT(BlueprintType)
struct FST_Obj
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group")
	FName Tag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group")
	bool IsVisible = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group")
	TArray<AActor*> Objects;
};