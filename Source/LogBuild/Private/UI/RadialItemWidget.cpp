// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "UI/RadialItemWidget.h"

#include "Components/Image.h"
#include "Engine/Texture2D.h"

void URadialItemWidget::SetIcon(UTexture2D* Texture)
{
	if (!Icon)
		return;
	
	if (Texture)
	{
		Icon->SetBrushFromTexture(Texture);
		Icon->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
	else
	{
		Icon->SetVisibility(ESlateVisibility::Hidden);
	}
}

void URadialItemWidget::SetHighlighted(bool bHighlighted)
{
	if (Highlight)
		Highlight->SetVisibility(bHighlighted ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
}
