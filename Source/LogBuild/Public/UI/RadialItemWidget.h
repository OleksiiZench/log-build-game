// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Blueprint/UserWidget.h"

#include "CoreMinimal.h"

#include "RadialItemWidget.generated.h"

class UImage;
class UTexture2D;




UCLASS(Abstract)
class LOGBUILD_API URadialItemWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetIcon(UTexture2D *Texture);
	void SetHighlighted(bool bHighlighted);
	
protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> Icon;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> Highlight;
};
