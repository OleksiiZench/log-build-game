// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "GameFramework/Character.h"

#include "CoreMinimal.h"
#include "Logging/LogMacros.h"

#include "LogBuildCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class UInteractionComponent;
class UBuildingComponent;
class UCarryComponent;
class UAnimMontage;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);




UCLASS(abstract)
class ALogBuildCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ALogBuildCharacter();
	
	UFUNCTION(BlueprintPure, Category="Hammer")
	bool IsHammerEquipped() const;
	
	USkeletalMeshComponent* GetFirstPersonMesh() const;
	UCameraComponent* GetFirstPersonCameraComponent() const;
	
	void OnHammerHit();

protected:
	virtual void BeginPlay() override;
	
	// ~Begin APawn interface
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	// ~End APawn interface
	
	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> MouseLookAction;
	
	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> InteractAction;
	
	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> PlaceAction;
	
	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> HammerAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> BuildMenuAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> DropAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> DemolishAction;
	
	UPROPERTY(EditAnywhere, Category="Hammer")
	TObjectPtr<UAnimMontage> HammerSwingMontage;
	
	
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoAim(float Yaw, float Pitch);

	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();
	
	UFUNCTION(BlueprintImplementableEvent, Category="Hammer")
	void OnHammerEquippedChanged(bool bEquipped);
	

	void MoveInput(const FInputActionValue& Value);
	void LookInput(const FInputActionValue& Value);
	void InteractInput();
	void PlaceInput();
	void DropInput();
	void HammerInput();
	void BuildMenuStartedInput();
	void BuildMenuCompletedInput();
	void DemolishInput();

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USkeletalMeshComponent> FirstPersonMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> FirstPersonCameraComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInteractionComponent> InteractionComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UBuildingComponent> BuildingComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCarryComponent> CarryComponent;
	
	bool bHammerEquipped;
	bool bSwinging;
	
	
	bool CanStartSwing() const;
	bool StartHammerSwing();
	
	void HandleHandsChanged();
	
	void OnSwingMontageEnded(UAnimMontage *Montage, bool bInterrupted);
};
