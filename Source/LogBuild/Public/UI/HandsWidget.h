// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Blueprint/UserWidget.h"

#include "CoreMinimal.h"

#include "HandsWidget.generated.h"

class UImage;
class UTexture2D;
class UCarryComponent;
enum class EHandItem : uint8;




UCLASS(Abstract)
class LOGBUILD_API UHandsWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void BindToCarry(UCarryComponent *InCarry);
	
protected:
	virtual void NativeDestruct() override;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> LeftIcon;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> RightIcon;
	
	UPROPERTY(EditAnywhere, Category="Hands")
	TObjectPtr<UTexture2D> LogIcon;
	
	UPROPERTY(EditAnywhere, Category="Hands")
	TObjectPtr<UTexture2D> HammerIcon;
	
private:
	void Refresh();
	void ShowItem(UImage *Icon, EHandItem Item);
	
	TWeakObjectPtr<UCarryComponent> Carry;
};
