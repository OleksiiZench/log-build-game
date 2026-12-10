// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "GameFramework/PlayerController.h"

#include "CoreMinimal.h"

#include "LogBuildPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;




UCLASS(abstract, config="Game")
class LOGBUILD_API ALogBuildPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	ALogBuildPlayerController();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> MobileControlsWidget;

	UPROPERTY(EditAnywhere, Config, Category = "Input|Touch Controls")
	bool bForceTouchControls = false;
	
	
	bool ShouldUseTouchControls() const;
};
