// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Player/LogBuildPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Engine/Texture2D.h"

#include "Player/LogBuildCameraManager.h"
#include "UI/HandsWidget.h"
#include "Carry/CarryComponent.h"
#include "UI/BuildRadialWidget.h"
#include "Building/BuildingComponent.h"
#include "Building/WallDefinition.h"

ALogBuildPlayerController::ALogBuildPlayerController()
{
	bBuildMenuOpen = false;
	
	PlayerCameraManagerClass = ALogBuildCameraManager::StaticClass();
}

void ALogBuildPlayerController::OpenBuildMenu(UBuildingComponent* Building)
{
	if (bBuildMenuOpen || !Building || !BuildRadialWidgetClass)
		return;
	
	if (!BuildRadialWidget)
	{
		BuildRadialWidget = CreateWidget<UBuildRadialWidget>(this, BuildRadialWidgetClass);
		if (!BuildRadialWidget)
			return;
		
		BuildRadialWidget->AddToPlayerScreen();
	}
	
	TArray<UTexture2D*> Icons;
	for (const TObjectPtr<UWallDefinition> &Wall : Building->GetWalls())
		Icons.Add(Wall ? Wall->MenuIcon.Get() : nullptr);
	
	BuildMenuTarget = Building;
	
	BuildRadialWidget->Open(Icons, Building->GetSelectedIndex() + 1);
	BuildRadialWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
	bBuildMenuOpen = true;
}

void ALogBuildPlayerController::CloseBuildMenu(bool bApply)
{
	if (!bBuildMenuOpen)
		return;
	
	bBuildMenuOpen = false;
	if (!BuildRadialWidget)
		return;
	
	const int32 Entry = BuildRadialWidget->GetHoveredEntry();
	BuildRadialWidget->SetVisibility(ESlateVisibility::Collapsed);
	
	if (bApply && Entry != INDEX_NONE)
	{
		if (UBuildingComponent *Building = BuildMenuTarget.Get())
			Building->SelectWall(Entry - 1);
	}
}

bool ALogBuildPlayerController::IsBuildMenuOpen() const
{
	return bBuildMenuOpen;
}

void ALogBuildPlayerController::AddBuildMenuInput(const FVector2D& Delta)
{
	if (bBuildMenuOpen && BuildRadialWidget)
		BuildRadialWidget->AddInput(Delta);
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
