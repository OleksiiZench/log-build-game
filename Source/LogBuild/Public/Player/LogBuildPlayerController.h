// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "GameFramework/PlayerController.h"

#include "CoreMinimal.h"

#include "LogBuildPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;
class UHandsWidget;




UCLASS(abstract)
class LOGBUILD_API ALogBuildPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	ALogBuildPlayerController();

protected:
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn *InPawn) override;
	
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;
	
	UPROPERTY(EditAnywhere, Category="UI")
	TSubclassOf<UUserWidget> CrosshairWidgetClass;
	
	UPROPERTY(EditAnywhere, Category="UI")
	TSubclassOf<UHandsWidget> HandsWidgetClass;
	
private:
	UPROPERTY()
	TObjectPtr<UUserWidget> CrosshairWidget;
	
	UPROPERTY()
	TObjectPtr<UHandsWidget> HandsWidget;
};
