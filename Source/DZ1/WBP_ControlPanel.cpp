#include "WBP_ControlPanel.h"
#include "GameManager.h"
#include "WBP_GroupText.h"
#include "Components/Button.h"
#include "Components/VerticalBox.h"

void UWBP_ControlPanel::NativeConstruct()
{
    Super::NativeConstruct();

    if (HideAllButton)
    {
        HideAllButton->OnClicked.AddDynamic(this, &UWBP_ControlPanel::OnHideAllClicked);
    }

    if (ShowAllButton)
    {
        ShowAllButton->OnClicked.AddDynamic(this, &UWBP_ControlPanel::OnShowAllClicked);
    }
}

void UWBP_ControlPanel::NativeDestruct()
{
    if (GameManager)
    {
        GameManager->OnGroupsUpdated.RemoveDynamic(this, &UWBP_ControlPanel::OnGroupsUpdated);
        GameManager->OnGroupVisibilityToggled.RemoveDynamic(this, &UWBP_ControlPanel::OnSingleGroupVisibilityToggled);
    }

    Super::NativeDestruct();
}

void UWBP_ControlPanel::BindToGameManager(AGameManager* InGameManager)
{
    GameManager = InGameManager;

    if (GameManager)
    {
        GameManager->OnGroupsUpdated.AddDynamic(this, &UWBP_ControlPanel::OnGroupsUpdated);
        GameManager->OnGroupVisibilityToggled.AddDynamic(this, &UWBP_ControlPanel::OnSingleGroupVisibilityToggled);
        
        OnGroupsUpdated(GameManager->Groups);
    }
}

void UWBP_ControlPanel::OnHideAllClicked()
{
    if (GameManager)
    {
        GameManager->HideAllGroups();
        UpdateAllCheckboxes();
    }
}

void UWBP_ControlPanel::OnShowAllClicked()
{
    if (GameManager)
    {
        GameManager->ShowAllGroups();
        UpdateAllCheckboxes();
    }
}

void UWBP_ControlPanel::OnGroupVisibilityChanged(FName Tag, bool bIsVisible)
{
    if (GameManager)
    {
        GameManager->SetGroupVisibility(Tag, bIsVisible);
    }
}

void UWBP_ControlPanel::OnGroupsUpdated(const TArray<FST_Obj>& Groups)
{
    if (!GroupsContainer || !GroupWidgetClass) return;

    GroupsContainer->ClearChildren();
    GroupWidgetsMap.Empty();

    for (const FST_Obj& Group : Groups)
    {
        UWBP_GroupText* GroupWidget = CreateWidget<UWBP_GroupText>(this, GroupWidgetClass);
        if (GroupWidget)
        {
            if (GameManager)
            {
                GroupWidget->SetDisplayPrefix(GameManager->GroupTagPrefix);
            }

            GroupWidget->SetGroupInfo(Group);
            GroupWidget->OnGroupVisibilityChanged.AddDynamic(this, &UWBP_ControlPanel::OnGroupVisibilityChanged);
            GroupsContainer->AddChild(GroupWidget);
            GroupWidgetsMap.Add(Group.Tag, GroupWidget);
        }
    }
}

void UWBP_ControlPanel::OnSingleGroupVisibilityToggled(FName Tag)
{
    UWBP_GroupText** FoundWidget = GroupWidgetsMap.Find(Tag);
    if (FoundWidget && *FoundWidget)
    {
        if (GameManager)
        {
            for (const FST_Obj& Group : GameManager->Groups)
            {
                if (Group.Tag == Tag)
                {
                    (*FoundWidget)->SetGroupInfo(Group);
                    break;
                }
            }
        }
    }
}

void UWBP_ControlPanel::UpdateAllCheckboxes()
{
    if (GameManager)
    {
        for (auto& Pair : GroupWidgetsMap)
        {
            FName Tag = Pair.Key;
            UWBP_GroupText* Widget = Pair.Value;
            
            if (Widget)
            {
                for (const FST_Obj& Group : GameManager->Groups)
                {
                    if (Group.Tag == Tag)
                    {
                        Widget->SetGroupInfo(Group);
                        break;
                    }
                }
            }
        }
    }
}