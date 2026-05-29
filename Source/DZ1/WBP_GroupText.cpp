#include "WBP_GroupText.h"
#include "Components/CheckBox.h"
#include "Components/TextBlock.h"

void UWBP_GroupText::NativeConstruct()
{
	Super::NativeConstruct();

	if (GroupCheckBox)
	{
		GroupCheckBox->OnCheckStateChanged.AddDynamic(this, &UWBP_GroupText::OnCheckBoxStateChanged);
	}
}

void UWBP_GroupText::SetDisplayPrefix(const FString& InPrefix)
{
	DisplayPrefix = InPrefix;
}

void UWBP_GroupText::SetGroupInfo(const FST_Obj& GroupInfo)
{
	CurrentGroup = GroupInfo;

	if (GroupText)
	{
		FString TagString = GroupInfo.Tag.ToString();

		if (!DisplayPrefix.IsEmpty() && TagString.StartsWith(DisplayPrefix, ESearchCase::IgnoreCase))
		{
			TagString.RightChopInline(DisplayPrefix.Len());
			TagString.TrimStartInline();
		}

		FString DisplayName;
		for (int32 i = 0; i < TagString.Len(); i++)
		{
			TCHAR c = TagString[i];
			if (i > 0 && FChar::IsUpper(c) && !FChar::IsUpper(TagString[i - 1]) && TagString[i - 1] != ' ')
			{
				DisplayName += TEXT(" ");
			}
			DisplayName += c;
		}

		if (DisplayName.IsEmpty())
		{
			DisplayName = GroupInfo.Tag.ToString();
		}

		GroupText->SetText(FText::FromString(DisplayName));
	}

	if (GroupCheckBox)
	{
		GroupCheckBox->SetIsChecked(GroupInfo.IsVisible);
	}
}

void UWBP_GroupText::OnCheckBoxStateChanged(bool bIsChecked)
{
	CurrentGroup.IsVisible = bIsChecked;
	OnGroupVisibilityChanged.Broadcast(CurrentGroup.Tag, bIsChecked);
}