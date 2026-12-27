// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#include "Character/LogBuildCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimMontage.h"

#include "LogBuild.h"
#include "Interaction/InteractionComponent.h"
#include "Building/BuildingComponent.h"
#include "Carry/CarryComponent.h"
#include "Player/LogBuildPlayerController.h"

ALogBuildCharacter::ALogBuildCharacter()
{
	bHammerEquipped = false;
	bSwinging = false;
	
	GetCapsuleComponent()->InitCapsuleSize(34.0f, 96.0f);
	
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));
	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;
	
	InteractionComponent = CreateDefaultSubobject<UInteractionComponent>(TEXT("Interaction Component"));
	
	BuildingComponent = CreateDefaultSubobject<UBuildingComponent>(TEXT("Building Component"));
	
	CarryComponent = CreateDefaultSubobject<UCarryComponent>(TEXT("Carry Component"));

	// Configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
}

bool ALogBuildCharacter::IsHammerEquipped() const
{
	return bHammerEquipped;
}

USkeletalMeshComponent* ALogBuildCharacter::GetFirstPersonMesh() const
{
	return FirstPersonMesh;
}

UCameraComponent* ALogBuildCharacter::GetFirstPersonCameraComponent() const
{
	return FirstPersonCameraComponent;
}

void ALogBuildCharacter::OnHammerHit()
{
	BuildingComponent->CommitPlacement();
	BuildingComponent->CommitDemolish();
}

void ALogBuildCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	CarryComponent->OnHandsChanged.AddUObject(this, &ALogBuildCharacter::HandleHandsChanged);
}

void ALogBuildCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ALogBuildCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ALogBuildCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ALogBuildCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ALogBuildCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ALogBuildCharacter::LookInput);
	
		// Interaction
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ALogBuildCharacter::InteractInput);
		EnhancedInputComponent->BindAction(DropAction, ETriggerEvent::Started, this, &ALogBuildCharacter::DropInput);
		
		// Building
		EnhancedInputComponent->BindAction(PlaceAction, ETriggerEvent::Started, this, &ALogBuildCharacter::PlaceInput);
		EnhancedInputComponent->BindAction(HammerAction, ETriggerEvent::Started, this, &ALogBuildCharacter::HammerInput);
		EnhancedInputComponent->BindAction(BuildMenuAction, ETriggerEvent::Started, this, &ALogBuildCharacter::BuildMenuStartedInput);
		EnhancedInputComponent->BindAction(BuildMenuAction, ETriggerEvent::Completed, this, &ALogBuildCharacter::BuildMenuCompletedInput);
		EnhancedInputComponent->BindAction(DemolishAction, ETriggerEvent::Started, this, &ALogBuildCharacter::DemolishInput);
	}
	else
	{
		UE_LOG(LogLogBuild, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void ALogBuildCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ALogBuildCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void ALogBuildCharacter::DoJumpStart()
{
	Jump();
}

void ALogBuildCharacter::DoJumpEnd()
{
	StopJumping();
}

void ALogBuildCharacter::MoveInput(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	DoMove(MovementVector.X, MovementVector.Y);
}

void ALogBuildCharacter::LookInput(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();
	
	ALogBuildPlayerController *PC = Cast<ALogBuildPlayerController>(GetController());
	if (PC && PC->IsBuildMenuOpen())
	{
		PC->AddBuildMenuInput(LookAxisVector);
		return;
	}
	
	DoAim(LookAxisVector.X, LookAxisVector.Y);
}

void ALogBuildCharacter::InteractInput()
{
	InteractionComponent->TryInteract();
}

void ALogBuildCharacter::PlaceInput()
{
	if (!CanStartSwing() || !BuildingComponent->BeginPlacement())
		return;
	
	if (!StartHammerSwing())
		BuildingComponent->CancelPlacement();
}

void ALogBuildCharacter::DropInput()
{
	CarryComponent->DropLog();
}

void ALogBuildCharacter::HammerInput()
{
	CarryComponent->ToggleHammer();
}

void ALogBuildCharacter::BuildMenuStartedInput()
{
	if (!bHammerEquipped)
		return;
	
	if (ALogBuildPlayerController *PC = Cast<ALogBuildPlayerController>(GetController()))
		PC->OpenBuildMenu(BuildingComponent);
}

void ALogBuildCharacter::BuildMenuCompletedInput()
{
	if (ALogBuildPlayerController *PC = Cast<ALogBuildPlayerController>(GetController()))
		PC->CloseBuildMenu(true);
}

void ALogBuildCharacter::DemolishInput()
{
	if (!CanStartSwing() || !BuildingComponent->BeginDemolish())
		return;
	
	if (!StartHammerSwing())
		BuildingComponent->CancelDemolish();
}

bool ALogBuildCharacter::CanStartSwing() const
{
	const ALogBuildPlayerController *PC = Cast<ALogBuildPlayerController>(GetController());
	if (PC && PC->IsBuildMenuOpen())
		return false;
	
	return bHammerEquipped && !bSwinging && HammerSwingMontage;
}

bool ALogBuildCharacter::StartHammerSwing()
{
	UAnimInstance *AnimInstance = GetMesh()->GetAnimInstance();
	if (!AnimInstance || AnimInstance->Montage_Play(HammerSwingMontage) <= 0.0f)
		return false;
	
	bSwinging = true;
	
	FOnMontageEnded EndDelegate;
	EndDelegate.BindUObject(this, &ALogBuildCharacter::OnSwingMontageEnded);
	AnimInstance->Montage_SetEndDelegate(EndDelegate, HammerSwingMontage);
	
	return true;
}

void ALogBuildCharacter::HandleHandsChanged()
{
	const bool bNow = CarryComponent->IsHammerEquipped();
	if (bNow == bHammerEquipped)
		return;
	
	bHammerEquipped = bNow;
	if (!bNow)
	{
		if (ALogBuildPlayerController *PC = Cast<ALogBuildPlayerController>(GetController()))
			PC->CloseBuildMenu(false);
	
		BuildingComponent->SelectWall(INDEX_NONE);
		
		BuildingComponent->CancelPlacement();
		BuildingComponent->CancelDemolish();

		if (bSwinging)
		{
			if (UAnimInstance *AnimInstance = GetMesh()->GetAnimInstance())
				AnimInstance->Montage_Stop(0.1f, HammerSwingMontage);
		}
	}
	
	OnHammerEquippedChanged(bNow);
}

void ALogBuildCharacter::OnSwingMontageEnded(UAnimMontage *Montage, bool bInterrupted)
{
	bSwinging = false;
	
	if (BuildingComponent->HasPendingPlacement() || BuildingComponent->HasPendingDemolish())
	{
		if (!bInterrupted)
			UE_LOG(LogLogBuild, Warning, TEXT("Hammer swing ended without a hit notify, action was not performed"));
	
		BuildingComponent->CancelPlacement();
		BuildingComponent->CancelDemolish();
	}
}
