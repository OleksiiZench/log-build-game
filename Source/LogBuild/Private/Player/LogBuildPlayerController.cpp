// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Player/LogBuildPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"

#include "Player/LogBuildCameraManager.h"
#include "UI/HandsWidget.h"
#include "Carry/CarryComponent.h"

ALogBuildPlayerController::ALogBuildPlayerController()
{
	PlayerCameraManagerClass = ALogBuildCameraManager::StaticClass();
}

void ALogBuildPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (IsLocalPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}
		}
		
		if (CrosshairWidgetClass)
		{
			CrosshairWidget = CreateWidget<UUserWidget>(this, CrosshairWidgetClass);
			if (CrosshairWidget)
				CrosshairWidget->AddToPlayerScreen(0);
		}
	}
}

void ALogBuildPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	if (!IsLocalController() || !HandsWidgetClass)
		return;
	
	if (!HandsWidget)
	{
		HandsWidget = CreateWidget<UHandsWidget>(this, HandsWidgetClass);
		if (HandsWidget)
			HandsWidget->AddToPlayerScreen();
	}
	
	if (HandsWidget)
		HandsWidget->BindToCarry(InPawn ? InPawn->FindComponentByClass<UCarryComponent>() : nullptr);
}
