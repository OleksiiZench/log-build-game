// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "UI/HandsWidget.h"

#include "Components/Image.h"
#include "Engine/Texture2D.h"

#include "Carry/CarryComponent.h"

void UHandsWidget::BindToCarry(UCarryComponent* InCarry)
{
	if (UCarryComponent *Old = Carry.Get())
		Old->OnHandsChanged.RemoveAll(this);
	
	Carry = InCarry;
	
	if (InCarry)
		InCarry->OnHandsChanged.AddUObject(this, &UHandsWidget::Refresh);
	
	Refresh();
}

void UHandsWidget::NativeDestruct()
{
	if (UCarryComponent *Old = Carry.Get())
		Old->OnHandsChanged.RemoveAll(this);
	
	Super::NativeDestruct();
}

void UHandsWidget::Refresh()
{
	const UCarryComponent *C = Carry.Get();
	
	ShowItem(LeftIcon, C ? C->GetHandItem(EHand::Left) : EHandItem::None);
	ShowItem(RightIcon, C ? C->GetHandItem(EHand::Right) : EHandItem::None);
}

void UHandsWidget::ShowItem(UImage* Icon, EHandItem Item)
{
	if (!Icon)
		return;
	
	UTexture2D *Texture = nullptr;
	if (Item == EHandItem::Log)
		Texture = LogIcon;
	else if (Item == EHandItem::Hammer)
		Texture = HammerIcon;
	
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
