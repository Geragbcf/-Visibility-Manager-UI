#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ST_Obj.h"
#include "WBP_ControlPanel.generated.h"

UCLASS()
class DZ1_API UWBP_ControlPanel : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category = "Control Panel")
	void BindToGameManager(class AGameManager* InGameManager);

protected:
	UFUNCTION(BlueprintCallable, Category = "Control Panel")
	void OnHideAllClicked();

	UFUNCTION(BlueprintCallable, Category = "Control Panel")
	void OnShowAllClicked();

	UFUNCTION()
	void OnGroupVisibilityChanged(FName Tag, bool bIsVisible);

	UFUNCTION()
	void OnGroupsUpdated(const TArray<FST_Obj>& Groups);

	UFUNCTION()
	void OnSingleGroupVisibilityToggled(FName Tag);

private:
	UPROPERTY()
	class AGameManager* GameManager;

	UPROPERTY()
	TMap<FName, class UWBP_GroupText*> GroupWidgetsMap;

	UPROPERTY(meta = (BindWidget))
	class UButton* HideAllButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* ShowAllButton;

	UPROPERTY(meta = (BindWidget))
	class UVerticalBox* GroupsContainer;

	UPROPERTY(EditAnywhere, Category = "Control Panel")
	TSubclassOf<class UWBP_GroupText> GroupWidgetClass;

	void UpdateAllCheckboxes();
};