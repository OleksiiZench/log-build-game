// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "GameFramework/PlayerController.h"

#include "CoreMinimal.h"

#include "LogBuildPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;




UCLASS(abstract)
class LOGBUILD_API ALogBuildPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	ALogBuildPlayerController();

protected:
	virtual void SetupInputComponent() override;
	
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;
	
	UPROPERTY(EditAnywhere, Category="UI")
	TSubclassOf<UUserWidget> CrosshairWidgetClass;
	
private:
	UPROPERTY()
	TObjectPtr<UUserWidget> CrosshairWidget;
};
