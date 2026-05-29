#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ST_Obj.h"
#include "WBP_GroupText.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGroupVisibilityChanged, FName, Tag, bool, bIsVisible);

UCLASS()
class DZ1_API UWBP_GroupText : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "Group")
	void SetGroupInfo(const FST_Obj& GroupInfo);

	UFUNCTION(BlueprintCallable, Category = "Group")
	void SetDisplayPrefix(const FString& InPrefix);

	UFUNCTION(BlueprintCallable, Category = "Group")
	bool GetGroupVisibility() const { return CurrentGroup.IsVisible; }

	UPROPERTY(BlueprintAssignable, Category = "Group")
	FOnGroupVisibilityChanged OnGroupVisibilityChanged;

protected:
	UFUNCTION(BlueprintCallable, Category = "Group")
	void OnCheckBoxStateChanged(bool bIsChecked);

private:
	FST_Obj CurrentGroup;

	FString DisplayPrefix;

	UPROPERTY(meta = (BindWidget))
	class UCheckBox* GroupCheckBox;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* GroupText;
};