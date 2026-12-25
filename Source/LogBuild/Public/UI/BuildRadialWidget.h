// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Blueprint/UserWidget.h"

#include "CoreMinimal.h"

#include "BuildRadialWidget.generated.h"

class UCanvasPanel;
class UTexture2D;
class URadialItemWidget;




UCLASS(Abstract)
class LOGBUILD_API UBuildRadialWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UBuildRadialWidget(const FObjectInitializer& ObjectInitializer);
	
	void Open(const TArray<UTexture2D*>& WallIcons, int32 InCurrentEntry);
	void AddInput(const FVector2D &Delta);
	int32 GetHoveredEntry() const;
	
protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCanvasPanel> ItemsPanel;
	
	UPROPERTY(EditAnywhere, Category="Radial")
	TSubclassOf<URadialItemWidget> ItemClass;
	
	UPROPERTY(EditAnywhere, Category="Radial")
	TObjectPtr<UTexture2D> NothingIcon;
	
	UPROPERTY(EditAnywhere, Category="Radial")
	float Radius;
	
	UPROPERTY(EditAnywhere, Category="Radial")
	float ItemSize;
	
	UPROPERTY(EditAnywhere, Category="Radial")
	float DeadZone;
	
	UPROPERTY(EditAnywhere, Category="Radial")
	float MaxInput;
	
private:
	void RefreshHighlight();
	
	UPROPERTY(Transient)
	TArray<TObjectPtr<URadialItemWidget>> Items;
	
	FVector2D Input;
	int32 HoveredEntry;
	int32 CurrentEntry;
};
