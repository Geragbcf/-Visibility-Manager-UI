#include "GameManager.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"

AGameManager::AGameManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AGameManager::BeginPlay()
{
    Super::BeginPlay();
    FindAndGroupObjects();
}

void AGameManager::FindAndGroupObjects()
{
    Groups.Empty();
    
    TArray<AActor*> AllActors;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ActorClassFilter, AllActors);

    TMap<FName, TArray<AActor*>> TagToActorsMap;

    for (AActor* Actor : AllActors)
    {
        if (!Actor) continue;

        for (const FName& Tag : Actor->Tags)
        {
            if (bUseTagPrefix && !Tag.ToString().StartsWith(GroupTagPrefix))
                continue;

            TagToActorsMap.FindOrAdd(Tag).Add(Actor);
        }
    }

    for (const auto& Pair : TagToActorsMap)
    {
        FST_Obj NewGroup;
        NewGroup.Tag = Pair.Key;
        NewGroup.IsVisible = true;
        NewGroup.Objects = Pair.Value;
        Groups.Add(NewGroup);
    }

    Groups.Sort([](const FST_Obj& A, const FST_Obj& B) {
        return A.Tag.LexicalLess(B.Tag);
    });

    OnGroupsUpdated.Broadcast(Groups);
}

void AGameManager::SetGroupVisibility(FName Tag, bool bIsVisible)
{
    for (FST_Obj& Group : Groups)
    {
        if (Group.Tag == Tag)
        {
            Group.IsVisible = bIsVisible;
            
            for (AActor* Actor : Group.Objects)
            {
                if (Actor)
                {
                    Actor->SetActorHiddenInGame(!bIsVisible);
                }
            }
            OnGroupVisibilityToggled.Broadcast(Tag);
            break;
        }
    }
}

void AGameManager::HideAllGroups()
{
    for (FST_Obj& Group : Groups)
    {
        SetGroupVisibility(Group.Tag, false);
    }
    
    OnGroupsUpdated.Broadcast(Groups);
}

void AGameManager::ShowAllGroups()
{
    for (FST_Obj& Group : Groups)
    {
        SetGroupVisibility(Group.Tag, true);
    }
    
    OnGroupsUpdated.Broadcast(Groups);
}

TArray<FName> AGameManager::GetAllUniqueTags() const
{
    TArray<FName> UniqueTags;
    
    for (const FST_Obj& Group : Groups)
    {
        UniqueTags.AddUnique(Group.Tag);
    }
    
    return UniqueTags;
}