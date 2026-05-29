#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ST_Obj.h"
#include "GameManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGroupsUpdated, const TArray<FST_Obj>&, Groups);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGroupVisibilityToggled, FName, Tag);

UCLASS()
class DZ1_API AGameManager : public AActor
{
	GENERATED_BODY()

public:
	AGameManager();

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Groups")
	TArray<FST_Obj> Groups;

	UPROPERTY(BlueprintAssignable, Category = "UI")
	FOnGroupsUpdated OnGroupsUpdated;

	UPROPERTY(BlueprintAssignable, Category = "UI")
	FOnGroupVisibilityToggled OnGroupVisibilityToggled;

	UFUNCTION(BlueprintCallable, Category = "Groups")
	void FindAndGroupObjects();

	UFUNCTION(BlueprintCallable, Category = "Groups")
	void SetGroupVisibility(FName Tag, bool bIsVisible);

	UFUNCTION(BlueprintCallable, Category = "Groups")
	void HideAllGroups();

	UFUNCTION(BlueprintCallable, Category = "Groups")
	void ShowAllGroups();

	UFUNCTION(BlueprintCallable, Category = "Groups")
	TArray<FName> GetAllUniqueTags() const;
	
	UPROPERTY(EditAnywhere, Category = "Settings")
	FString GroupTagPrefix = "Group_";

	UPROPERTY(EditAnywhere, Category = "Settings")
	bool bUseTagPrefix = false;

	UPROPERTY(EditAnywhere, Category = "Settings")
	TSubclassOf<AActor> ActorClassFilter = AActor::StaticClass();
};