// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "UI/BuildRadialWidget.h"

#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Engine/Texture2D.h"

#include "UI/RadialItemWidget.h"

UBuildRadialWidget::UBuildRadialWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Radius = 220.0f;
	ItemSize = 128.0f;
	DeadZone = 40.0f;
	MaxInput = 150.0f;
	Input = FVector2D::ZeroVector;
	HoveredEntry = INDEX_NONE;
	CurrentEntry = INDEX_NONE;
}

void UBuildRadialWidget::Open(const TArray<UTexture2D*>& WallIcons, int32 InCurrentEntry)
{
	if (!ItemsPanel || !ItemClass)
		return;
	
	ItemsPanel->ClearChildren();
	Items.Reset();
	
	TArray<UTexture2D*> Icons;
	Icons.Add(NothingIcon);
	Icons.Append(WallIcons);
	
	const int32 Count = Icons.Num();
	for (int32 i = 0; i < Count; ++i)
	{
		URadialItemWidget *Item = CreateWidget<URadialItemWidget>(this, ItemClass);
		Items.Add(Item);
		if (!Item)
			continue;
		
		Item->SetIcon(Icons[i]);
		
		const double Angle = FMath::DegreesToRadians(360.0 * i / Count);
		const FVector2D Direction(FMath::Sin(Angle), -FMath::Cos(Angle));
		
		UCanvasPanelSlot *CanvasSlot = ItemsPanel->AddChildToCanvas(Item);
		CanvasSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
		CanvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		CanvasSlot->SetSize(FVector2D(ItemSize, ItemSize));
		CanvasSlot->SetPosition(Direction * Radius);
	}
	
	Input = FVector2D::ZeroVector;
	HoveredEntry = INDEX_NONE;
	CurrentEntry = InCurrentEntry;
	RefreshHighlight();
}

void UBuildRadialWidget::AddInput(const FVector2D& Delta)
{
	const int32 Count = Items.Num();
	if (Count == 0)
		return;
	
	Input = (Input + Delta).GetClampedToMaxSize(MaxInput);
	
	if (Input.Size() < DeadZone)
	{
		HoveredEntry = INDEX_NONE;
	}
	else
	{
		double Angle = FMath::RadiansToDegrees(FMath::Atan2(Input.X, -Input.Y));
		if (Angle < 0.0)
			Angle += 360.0;
		
		const double SectorSize = 360.0 / Count;
		HoveredEntry = FMath::FloorToInt((Angle + SectorSize * 0.5) / SectorSize) % Count;
	}
	
	RefreshHighlight();
}

int32 UBuildRadialWidget::GetHoveredEntry() const
{
	return HoveredEntry;
}

void UBuildRadialWidget::RefreshHighlight()
{
	const int32 Shown = HoveredEntry != INDEX_NONE ? HoveredEntry : CurrentEntry;
	
	for (int32 i = 0; i < Items.Num(); ++i)
	{
		if (Items[i])
			Items[i]->SetHighlighted(i == Shown);
	}
}
