// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Animation/AnimNotifies/AnimNotify.h"

#include "CoreMinimal.h"

#include "AnimNotify_HammerHit.generated.h"




UCLASS()
class LOGBUILD_API UAnimNotify_HammerHit : public UAnimNotify
{
	GENERATED_BODY()
	
public:
	virtual void Notify(USkeletalMeshComponent *MeshComp, UAnimSequenceBase *Animation, const FAnimNotifyEventReference &EventReference) override;
};
