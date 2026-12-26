// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Anim/AnimNotify_HammerHit.h"

#include "Components/SkeletalMeshComponent.h"

#include "Character/LogBuildCharacter.h"

void UAnimNotify_HammerHit::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (!MeshComp)
		return;
	
	if (ALogBuildCharacter *Character = Cast<ALogBuildCharacter>(MeshComp->GetOwner()))
		Character->OnHammerHit();
}
