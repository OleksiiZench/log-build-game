// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "GameFramework/PlayerController.h"

#include "CoreMinimal.h"

#include "LogBuildPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;
class UHandsWidget;
class UBuildRadialWidget;
class UBuildingComponent;




UCLASS(abstract)
class LOGBUILD_API ALogBuildPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	ALogBuildPlayerController();
	
	void OpenBuildMenu(UBuildingComponent *Building);
	void CloseBuildMenu(bool bApply);
	bool IsBuildMenuOpen() const;
	void AddBuildMenuInput(const FVector2D &Delta);

protected:
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn *InPawn) override;
	
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;
	
	UPROPERTY(EditAnywhere, Category="UI")
	TSubclassOf<UUserWidget> CrosshairWidgetClass;
	
	UPROPERTY(EditAnywhere, Category="UI")
	TSubclassOf<UHandsWidget> HandsWidgetClass;
	
	UPROPERTY(EditAnywhere, Category="UI")
	TSubclassOf<UBuildRadialWidget> BuildRadialWidgetClass;
	
private:
	UPROPERTY()
	TObjectPtr<UUserWidget> CrosshairWidget;
	
	UPROPERTY()
	TObjectPtr<UHandsWidget> HandsWidget;
	
	UPROPERTY()
	TObjectPtr<UBuildRadialWidget> BuildRadialWidget;
	
	TWeakObjectPtr<UBuildingComponent> BuildMenuTarget;
	bool bBuildMenuOpen;
};
